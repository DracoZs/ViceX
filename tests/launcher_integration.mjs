// End-to-end tests of the unified launcher: the real ViceX.exe (a test build,
// VICEX_TEST_ENDPOINTS) against a local stand-in for GTA Hub that answers like
// its Gitea API, over real HTTP through WinHTTP, with real downloads, installs,
// migrations and self-updates in a scratch folder. Nothing touches the
// player's own folders or the real GTA Hub.
//
//   build\build-launcher.bat test        (build\test\ViceX.exe)
//   build\build-launcher.bat test next   (build\test-next\ViceX.exe, launcher x.y.1)
//   node tests/launcher_integration.mjs [scratch folder]
//
// Each scenario starts ViceX.exe --smoke-test <out.json> [--smoke-action ...]
// with VICEX_TEST_GTAHUB pointing at the stand-in and VICEX_TEST_HOME at a
// fresh folder, waits for it to exit, and checks what it wrote and what it
// left on disk.
import { execFileSync, spawn } from "node:child_process";
import { copyFileSync, existsSync, mkdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import http from "node:http";
import { tmpdir } from "node:os";
import { dirname, join } from "node:path";
import { fileURLToPath } from "node:url";
import { sha256, zip } from "../tools/lib/zip.mjs";

const root = join(dirname(fileURLToPath(import.meta.url)), "..");
// CMake's test passes its own builds (VICEX_IT_EXE, VICEX_IT_NEXT_EXE).
const exe = process.env.VICEX_IT_EXE || join(root, "build", "test", "ViceX.exe");
const nextExe = process.env.VICEX_IT_NEXT_EXE || join(root, "build", "test-next", "ViceX.exe");
const work = process.argv[2] ?? join(tmpdir(), "vicex-launcher-it");
for (const file of [exe, nextExe]) {
  if (!existsSync(file)) {
    console.error(`No ${file}: run build\\build-launcher.bat test (and "test next") first.`);
    process.exit(1);
  }
}

// ---------- The stand-in for GTA Hub ----------

const hub = {
  repos: new Map(), // "Draco/ViceX-darner" -> releases (Gitea JSON objects)
  files: new Map(), // attachment id -> Buffer
  mode: { api: "ok", dropOnce: new Set(), dropped: new Set() },
  log: [],
};
let port = 0;
const base = () => `http://127.0.0.1:${port}`;

const server = http.createServer((req, res) => {
  const url = new URL(req.url, base());
  hub.log.push(`${req.method} ${url.pathname}${req.headers.range ? ` range=${req.headers.range}` : ""}`);
  const api = /^\/api\/v1\/repos\/([^/]+\/[^/]+)\/releases$/.exec(url.pathname);
  if (api) {
    if (hub.mode.api === "503") {
      res.writeHead(503, { "content-type": "text/plain" });
      res.end("maintenance");
      return;
    }
    if (hub.mode.api === "garbled") {
      res.writeHead(200, { "content-type": "application/json" });
      res.end('{"not": "a list"');
      return;
    }
    res.writeHead(200, { "content-type": "application/json" });
    res.end(JSON.stringify(hub.repos.get(api[1]) ?? []));
    return;
  }
  // Gitea answers release downloads with a redirect to the attachment.
  const download = /^\/([^/]+\/[^/]+)\/releases\/download\/([^/]+)\/([^/]+)$/.exec(url.pathname);
  if (download) {
    const id = `${download[1]}/${download[2]}/${decodeURIComponent(download[3])}`;
    if (!hub.files.has(id)) {
      res.writeHead(404);
      res.end();
      return;
    }
    res.writeHead(302, { location: `/attachments/${encodeURIComponent(id)}` });
    res.end();
    return;
  }
  const attachment = /^\/attachments\/(.+)$/.exec(url.pathname);
  if (attachment) {
    const id = decodeURIComponent(attachment[1]);
    const data = hub.files.get(id);
    if (!data) {
      res.writeHead(404);
      res.end();
      return;
    }
    let start = 0;
    const range = /^bytes=(\d+)-$/.exec(req.headers.range ?? "");
    if (range) start = Number(range[1]);
    if (start >= data.length) {
      res.writeHead(416);
      res.end();
      return;
    }
    const body = data.subarray(start);
    const headers = { "content-type": "application/octet-stream", "content-length": body.length, "accept-ranges": "bytes" };
    if (range) headers["content-range"] = `bytes ${start}-${data.length - 1}/${data.length}`;
    res.writeHead(range ? 206 : 200, headers);
    const name = id.split("/").pop();
    if (hub.mode.dropOnce.has(name) && !hub.mode.dropped.has(name) && !range) {
      // The connection breaks halfway, once.
      hub.mode.dropped.add(name);
      res.write(body.subarray(0, Math.floor(body.length / 2)), () => setTimeout(() => res.socket.destroy(), 50));
      return;
    }
    res.end(body);
    return;
  }
  res.writeHead(404);
  res.end();
});

function resetHub() {
  hub.repos = new Map([["Draco/ViceX-darner", []], ["Draco/ViceX-Larp", []]]);
  hub.files = new Map();
  hub.mode = { api: "ok", dropOnce: new Set(), dropped: new Set() };
  hub.log = [];
}

// A release with assets and a SHA256SUMS.txt (optionally lying about one).
function publish(repo, tag, assets, { prerelease = false, badSum = null } = {}) {
  const sums = assets
    .map(({ name, data }) => `${name === badSum ? "0".repeat(64) : sha256(data)}  ${name}`)
    .join("\n");
  const all = [...assets, { name: "SHA256SUMS.txt", data: Buffer.from(`${sums}\n`) }];
  for (const { name, data } of all) hub.files.set(`${repo}/${tag}/${name}`, data);
  hub.repos.get(repo).unshift({
    tag_name: tag,
    name: `ViceX ${tag}`,
    body: `## ${tag}\n- Test release for the launcher's integration tests.`,
    draft: false,
    prerelease,
    published_at: "2026-12-08T10:00:00Z",
    html_url: `${base()}/${repo}/releases/tag/${tag}`,
    assets: all.map(({ name, data }) => ({
      name,
      size: data.length,
      browser_download_url: `${base()}/${repo}/releases/download/${tag}/${name}`,
    })),
  });
}

// A payload like the real one: loader, core, their sums, build.json.
function payload(product, version, { padding = 400 * 1024 } = {}) {
  const files = [
    { path: "vicex.dll", data: Buffer.from(`loader ${product} ${version}`) },
    // Big enough that a download takes several reads and can break halfway.
    { path: "vicex/vicex_core.dll", data: Buffer.concat([Buffer.from(`core ${version}`), Buffer.alloc(padding, 7)]) },
    { path: "vicex/TERMS.txt", data: Buffer.from("terms") },
    { path: "vicex/build.json", data: Buffer.from(`${JSON.stringify({ product, version })}\n`) },
  ];
  const sums = files.map((f) => `${sha256(f.data)}  ${f.path.replace(/\//g, "\\")}`).join("\r\n") + "\r\n";
  files.push({ path: "vicex/SHA256SUMS.txt", data: Buffer.from(sums) });
  return { files, zip: zip(files) };
}

function installFolder(folder, product, version, { manifest = true, settings = null, log = null } = {}) {
  const { files } = payload(product, version);
  for (const f of files) {
    const to = join(folder, f.path);
    mkdirSync(dirname(to), { recursive: true });
    writeFileSync(to, f.data);
  }
  if (manifest) {
    writeFileSync(
      join(folder, "vicex-install.json"),
      JSON.stringify({ product, version, release: `v${version}`, files: files.map((f) => f.path) }),
    );
  } else {
    rmSync(join(folder, "vicex", "build.json"), { force: true });
  }
  if (settings !== null) writeFileSync(join(folder, "vicex", "settings.ini"), settings);
  if (log !== null) writeFileSync(join(folder, "vicex", "vicex.log"), log);
}

// ---------- Running the launcher ----------

let scenarioCount = 0;
function scenarioHome(name) {
  const home = join(work, `${String(++scenarioCount).padStart(2, "0")}-${name}`);
  rmSync(home, { recursive: true, force: true });
  mkdirSync(home, { recursive: true });
  return home;
}

function run(home, { action = null, gtahub = base(), exePath = exe, seconds = 60, extraEnv = {} } = {}) {
  const out = join(home, "smoke.json");
  rmSync(out, { force: true });
  const args = ["--smoke-test", out, "--smoke-seconds", String(seconds)];
  if (action) args.push("--smoke-action", action);
  return new Promise((resolve, reject) => {
    const child = spawn(exePath, args, {
      env: { ...process.env, VICEX_TEST_GTAHUB: gtahub, VICEX_TEST_HOME: home, ...extraEnv },
      stdio: "ignore",
    });
    const timer = setTimeout(() => {
      child.kill();
      reject(new Error("ViceX.exe didn't finish in time"));
    }, (seconds + 30) * 1000);
    child.on("exit", (code) => {
      clearTimeout(timer);
      if (!existsSync(out)) return reject(new Error(`no ${out} (exit ${code})`));
      resolve(JSON.parse(readFileSync(out, "utf8")));
    });
  });
}

const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const edition = (result, key) => result.editions.find((e) => e.key === key);
const state = (home) => JSON.parse(readFileSync(join(home, "LocalAppData", "ViceX", "launcher.json"), "utf8"));
const fileVersion = (file) =>
  execFileSync("powershell", ["-NoProfile", "-Command", `(Get-Item -LiteralPath '${file}').VersionInfo.FileVersion`], {
    encoding: "utf8",
  }).trim();
// The launcher's own version (LauncherVersion.h) and the "next" build's, read
// from the exes so the tests don't need changing with each release.
const CUR = fileVersion(exe);
const NEXT = fileVersion(nextExe);

let failures = 0;
let passes = 0;
function check(name, ok, detail = "") {
  if (ok) {
    passes++;
  } else {
    failures++;
    console.log(`    FAIL ${name}${detail ? `: ${detail}` : ""}`);
  }
}

const scenarios = [];
const scenario = (name, fn) => scenarios.push({ name, fn });

// ---------- Scenarios ----------

scenario("first run, nothing installed: both editions offered, nothing downloaded", async () => {
  publish("Draco/ViceX-darner", "v1.1.0", [{ name: "ViceX-payload-1.1.0.zip", data: payload("darner", "1.1.0").zip }]);
  publish("Draco/ViceX-Larp", "v1.1.0", [{ name: "ViceX-payload-1.1.0.zip", data: payload("larp", "1.1.0").zip }]);
  const home = scenarioHome("first-run");
  const r = await run(home);
  check("settled", r.outcome === "settled", r.outcome);
  check("checked", r.checkedOnce && !r.offline, JSON.stringify(r));
  check("darner offered", edition(r, "darner").state === "not-installed" && edition(r, "darner").offer === "1.1.0");
  check("larp offered", edition(r, "larp").state === "not-installed" && edition(r, "larp").offer === "1.1.0");
  check("no download without consent", !hub.log.some((l) => l.includes("/releases/download/")), hub.log.join(" | "));
  check("no edition folder made", !existsSync(join(home, "vicex-darner")) && !existsSync(join(home, "vicex-larp")));
});

scenario("install darner: downloaded, checked, installed with a manifest", async () => {
  publish("Draco/ViceX-darner", "v1.1.0", [{ name: "ViceX-payload-1.1.0.zip", data: payload("darner", "1.1.0").zip }]);
  const home = scenarioHome("install-darner");
  const r = await run(home, { action: "install:darner" });
  const d = edition(r, "darner");
  check("up to date", d.state === "up-to-date", JSON.stringify(d));
  check("installed 1.1.0 by manifest", d.installed === "1.1.0" && d.how === "manifest");
  check("files there", existsSync(join(home, "vicex-darner", "vicex.dll")) && existsSync(join(home, "vicex-darner", "vicex", "vicex_core.dll")));
  check("download removed", !existsSync(join(home, "LocalAppData", "ViceX", "downloads", "v1.1.0")));
  check("notice", r.notices.some((n) => n.startsWith("Installed:")), r.notices.join(" | "));
});

scenario("update larp from an older launcher's folder: adopted, settings kept, previous version kept", async () => {
  publish("Draco/ViceX-Larp", "v1.1.0", [{ name: "ViceX-payload-1.1.0.zip", data: payload("larp", "1.1.0").zip }]);
  const home = scenarioHome("migrate-update-larp");
  installFolder(join(home, "vicex"), "larp", "1.0.3", {
    manifest: false,
    settings: "[menu]\r\nkey=F6\r\n",
    log: "12:00:00  ViceX 1.0.3 started\r\n12:00:01  loader in larp.exe\r\n",
  });
  writeFileSync(join(home, "vicex", "vicex", "my-recording.txt"), "player's own file");
  // USERPROFILE as the scratch home, to see Copy diagnostics hide it.
  const first = await run(home, { extraEnv: { USERPROFILE: home } });
  const l = edition(first, "larp");
  check("diagnostics: the end of vicex.log", first.diagnostics.includes("end of vicex.log") && first.diagnostics.includes("loader in larp.exe"), first.diagnostics);
  check("diagnostics: the user folder hidden", !first.diagnostics.includes(home) && first.diagnostics.includes("%USERPROFILE%"), first.diagnostics);
  check("adopted as larp", l.present && l.installed === "1.0.3" && l.how === "log", JSON.stringify(l));
  check("update offered", l.state === "update-available" && l.offer === "1.1.0");
  check("migration noticed", first.notices.some((n) => n.startsWith("Your ViceX folder was found")), first.notices.join(" | "));
  check("folder not moved", existsSync(join(home, "vicex", "vicex.dll")));
  const r = await run(home, { action: "install:larp" });
  const after = edition(r, "larp");
  check("updated", after.state === "up-to-date" && after.installed === "1.1.0", JSON.stringify(after));
  check("settings kept", readFileSync(join(home, "vicex", "vicex", "settings.ini"), "utf8") === "[menu]\r\nkey=F6\r\n");
  check("player's file kept", existsSync(join(home, "vicex", "vicex", "my-recording.txt")));
  check("log kept", readFileSync(join(home, "vicex", "vicex", "vicex.log"), "utf8").includes("1.0.3 started"));
  check("previous kept", existsSync(join(home, "vicex.previous", "vicex.dll")) && after.backup);
  // Restore goes back to 1.0.3 with the newest settings.
  writeFileSync(join(home, "vicex", "vicex", "settings.ini"), "[menu]\r\nkey=F7\r\n");
  const back = await run(home, { action: "restore:larp" });
  const restored = edition(back, "larp");
  check("restored 1.0.3", restored.installed === "1.0.3", JSON.stringify(restored));
  check("newest settings carried back", readFileSync(join(home, "vicex", "vicex", "settings.ini"), "utf8").includes("F7"));
  check("rolled-back copy kept", existsSync(join(home, "vicex.rolledback", "vicex.dll")));
});

scenario("both editions have updates; the launcher too", async () => {
  publish("Draco/ViceX-darner", "v1.2.0", [{ name: "ViceX-payload-1.2.0.zip", data: payload("darner", "1.2.0").zip }]);
  publish("Draco/ViceX-Larp", "v1.2.0", [{ name: "ViceX-payload-1.2.0.zip", data: payload("larp", "1.2.0").zip }]);
  publish("Draco/ViceX-Larp", `launcher-v${NEXT}`, [{ name: `ViceX-Launcher-${NEXT}.exe`, data: readFileSync(nextExe) }]);
  const home = scenarioHome("all-updates");
  installFolder(join(home, "vicex-darner"), "darner", "1.1.0");
  installFolder(join(home, "vicex-larp"), "larp", "1.1.0");
  const r = await run(home);
  check("darner update", edition(r, "darner").state === "update-available" && edition(r, "darner").offer === "1.2.0", JSON.stringify(r.editions));
  check("larp update", edition(r, "larp").state === "update-available" && edition(r, "larp").offer === "1.2.0");
  check("launcher update", r.launcherOffer === NEXT, r.launcherOffer);
  check("summary notice", r.notices.some((n) => n.startsWith("3 updates available")), r.notices.join(" | "));
});

scenario("everything up to date", async () => {
  publish("Draco/ViceX-darner", "v1.1.0", [{ name: "ViceX-payload-1.1.0.zip", data: payload("darner", "1.1.0").zip }]);
  publish("Draco/ViceX-Larp", "v1.1.0", [{ name: "ViceX-payload-1.1.0.zip", data: payload("larp", "1.1.0").zip }]);
  publish("Draco/ViceX-Larp", `launcher-v${CUR}`, [{ name: `ViceX-Launcher-${CUR}.exe`, data: readFileSync(exe) }]);
  const home = scenarioHome("up-to-date");
  installFolder(join(home, "vicex-darner"), "darner", "1.1.0");
  installFolder(join(home, "vicex-larp"), "larp", "1.1.0");
  const r = await run(home);
  check("darner", edition(r, "darner").state === "up-to-date");
  check("larp", edition(r, "larp").state === "up-to-date");
  check("no launcher offer", r.launcherOffer === "");
});

scenario("betas only offered when asked, or to a beta install", async () => {
  publish("Draco/ViceX-Larp", "v1.2.0-beta.1", [{ name: "ViceX-payload-1.2.0-beta.1.zip", data: payload("larp", "1.2.0-beta.1").zip }], { prerelease: true });
  const home = scenarioHome("betas");
  installFolder(join(home, "vicex-larp"), "larp", "1.1.0");
  installFolder(join(home, "vicex-darner"), "darner", "1.1.0-beta.2");
  publish("Draco/ViceX-darner", "v1.1.0-beta.3", [{ name: "ViceX-payload-1.1.0-beta.3.zip", data: payload("darner", "1.1.0-beta.3").zip }], { prerelease: true });
  const r = await run(home);
  check("stable install not offered a beta", edition(r, "larp").offer === "" && edition(r, "larp").state === "up-to-date", JSON.stringify(edition(r, "larp")));
  check("beta install offered the next beta", edition(r, "darner").offer === "1.1.0-beta.3", JSON.stringify(edition(r, "darner")));
});

scenario("offline: no connection at all", async () => {
  const home = scenarioHome("offline");
  installFolder(join(home, "vicex-darner"), "darner", "1.1.0");
  const r = await run(home, { gtahub: "http://127.0.0.1:9" });
  check("offline", r.offline === true, JSON.stringify(r));
  check("still shows the install", edition(r, "darner").state === "installed" && edition(r, "darner").installed === "1.1.0");
  check("offline notice", r.notices.some((n) => n.startsWith("You're offline")), r.notices.join(" | "));
});

scenario("GTA Hub answers 503", async () => {
  hub.mode.api = "503";
  const home = scenarioHome("hub-503");
  const r = await run(home);
  check("error names it", r.checkError.includes("503"), r.checkError);
  check("not offline", r.offline === false);
});

scenario("GTA Hub down: the saved list is used", async () => {
  publish("Draco/ViceX-darner", "v1.1.0", [{ name: "ViceX-payload-1.1.0.zip", data: payload("darner", "1.1.0").zip }]);
  const home = scenarioHome("hub-down-cache");
  const first = await run(home);
  check("first check fine", edition(first, "darner").offer === "1.1.0");
  // Make the saved list old, then take GTA Hub down.
  const file = join(home, "LocalAppData", "ViceX", "launcher.json");
  const saved = JSON.parse(readFileSync(file, "utf8"));
  for (const key of Object.keys(saved.cache ?? {})) saved.cache[key].fetchedAt -= 3600;
  writeFileSync(file, JSON.stringify(saved));
  hub.mode.api = "503";
  const r = await run(home);
  check("from cache", r.fromCache === true, JSON.stringify(r));
  check("offer still shown", edition(r, "darner").offer === "1.1.0");
});

scenario("garbled release list", async () => {
  hub.mode.api = "garbled";
  const home = scenarioHome("garbled");
  const r = await run(home);
  check("error says unreadable", r.checkError.includes("couldn't read"), r.checkError);
});

scenario("download breaks halfway: resumed and installed", async () => {
  publish("Draco/ViceX-darner", "v1.1.0", [{ name: "ViceX-payload-1.1.0.zip", data: payload("darner", "1.1.0", { padding: 3 * 1024 * 1024 }).zip }]);
  hub.mode.dropOnce.add("ViceX-payload-1.1.0.zip");
  const home = scenarioHome("interrupted");
  const r = await run(home, { action: "install:darner" });
  check("installed", edition(r, "darner").state === "up-to-date", JSON.stringify(edition(r, "darner")));
  check("dropped once", hub.mode.dropped.has("ViceX-payload-1.1.0.zip"));
  check("resumed with a range", hub.log.some((l) => l.includes("range=bytes=")), hub.log.join(" | "));
});

scenario("checksum mismatch: nothing installed, the current version untouched", async () => {
  publish("Draco/ViceX-darner", "v1.2.0", [{ name: "ViceX-payload-1.2.0.zip", data: payload("darner", "1.2.0").zip }], { badSum: "ViceX-payload-1.2.0.zip" });
  const home = scenarioHome("bad-checksum");
  installFolder(join(home, "vicex-darner"), "darner", "1.1.0", { settings: "mine" });
  const r = await run(home, { action: "install:darner" });
  const d = edition(r, "darner");
  check("error", d.state === "error" && d.error.length > 0, JSON.stringify(d));
  check("still 1.1.0", d.installed === "1.1.0");
  check("settings untouched", readFileSync(join(home, "vicex-darner", "vicex", "settings.ini"), "utf8") === "mine");
  check("no partial folder", !existsSync(join(home, "vicex-darner.new")));
});

scenario("payload of the wrong edition: refused", async () => {
  publish("Draco/ViceX-darner", "v1.2.0", [{ name: "ViceX-payload-1.2.0.zip", data: payload("larp", "1.2.0").zip }]);
  const home = scenarioHome("wrong-edition");
  const r = await run(home, { action: "install:darner" });
  const d = edition(r, "darner");
  check("refused", d.state === "error" && !d.present, JSON.stringify(d));
});

scenario("install while the game has ViceX open: refused, nothing changed", async () => {
  publish("Draco/ViceX-darner", "v1.2.0", [{ name: "ViceX-payload-1.2.0.zip", data: payload("darner", "1.2.0").zip }]);
  const home = scenarioHome("in-use");
  installFolder(join(home, "vicex-darner"), "darner", "1.1.0");
  const held = join(home, "vicex-darner", "vicex", "vicex_core.dll");
  // Like a running game: the file is open and can't be moved.
  const holder = spawn("powershell", [
    "-NoProfile",
    "-Command",
    `$f = [System.IO.File]::Open('${held}', 'Open', 'Read', 'Read'); Start-Sleep -Seconds 40; $f.Close()`,
  ], { stdio: "ignore" });
  await sleep(1500);
  const r = await run(home, { action: "install:darner" });
  holder.kill();
  const d = edition(r, "darner");
  check("error", d.state === "error" && d.error.includes("Close the game"), JSON.stringify(d));
  check("still 1.1.0", d.installed === "1.1.0");
  await sleep(500);
  check("no leftovers", !existsSync(join(home, "vicex-darner.new")));
});

scenario("legacy release (ViceX-<v>.exe with the payload inside) installs", async () => {
  const legacy = join(root, "release", "ViceX-1.1.0.exe");
  if (!existsSync(legacy)) {
    console.log("    (skipped: no release\\ViceX-1.1.0.exe)");
    return;
  }
  publish("Draco/ViceX-darner", "v1.1.0", [{ name: "ViceX-1.1.0.exe", data: readFileSync(legacy) }]);
  const home = scenarioHome("legacy-exe");
  const r = await run(home, { action: "install:darner" });
  const d = edition(r, "darner");
  check("installed from the exe", d.state === "up-to-date" && d.installed === "1.1.0", JSON.stringify(d));
});

// ---------- Self-update ----------

function launcherCopy(home) {
  const app = join(home, "app");
  mkdirSync(app, { recursive: true });
  copyFileSync(exe, join(app, "ViceX.exe"));
  return join(app, "ViceX.exe");
}

scenario("self-update: downloaded, swapped, new launcher confirms, settings kept", async () => {
  publish("Draco/ViceX-Larp", `launcher-v${NEXT}`, [{ name: `ViceX-Launcher-${NEXT}.exe`, data: readFileSync(nextExe) }]);
  const home = scenarioHome("self-update");
  const app = launcherCopy(home);
  // A setting to see on the other side.
  const settingsHome = join(home, "LocalAppData", "ViceX");
  mkdirSync(settingsHome, { recursive: true });
  writeFileSync(join(settingsHome, "launcher.json"), JSON.stringify({ settings: { includeBetas: true, checkOnStart: true } }));
  const r = await run(home, { action: "update-launcher", exePath: app });
  check("old launcher saw the offer", r.launcherOffer === NEXT, JSON.stringify(r));
  // The new one writes smoke-after.json once it has settled.
  const afterFile = join(home, "smoke-after.json");
  for (let i = 0; i < 60 && !existsSync(afterFile); i++) await sleep(500);
  check("new launcher ran", existsSync(afterFile));
  if (existsSync(afterFile)) {
    await sleep(500);
    const after = JSON.parse(readFileSync(afterFile, "utf8"));
    check(`new launcher is ${NEXT} and knows it was updated`, after.launcher === NEXT && after.afterUpdate === true, JSON.stringify(after));
    check("updated notice", after.notices.some((n) => n.startsWith("Launcher updated")), after.notices.join(" | "));
  }
  await sleep(6000);
  check(`exe on disk is ${NEXT}`, fileVersion(app) === NEXT, fileVersion(app));
  check("old exe cleaned up", !existsSync(`${app}.old`) && !existsSync(`${app}.new`));
  check("settings kept", state(home).settings.includeBetas === true);
});

scenario("self-update: new launcher doesn't start, the old one is put back", async () => {
  publish("Draco/ViceX-Larp", `launcher-v${NEXT}`, [{ name: `ViceX-Launcher-${NEXT}.exe`, data: readFileSync(nextExe) }]);
  const home = scenarioHome("self-update-crash");
  const app = launcherCopy(home);
  const r = await run(home, { action: "update-launcher", exePath: app, extraEnv: { VICEX_TEST_FAIL_AFTER_UPDATE: "1" } });
  check("error reported", r.launcherError.includes("put back"), JSON.stringify(r));
  check(`exe still ${CUR}`, fileVersion(app) === CUR, fileVersion(app));
  check("no .new left", !existsSync(`${app}.new`));
});

scenario("self-update: checksum mismatch, nothing replaced", async () => {
  publish("Draco/ViceX-Larp", `launcher-v${NEXT}`, [{ name: `ViceX-Launcher-${NEXT}.exe`, data: readFileSync(nextExe) }], { badSum: `ViceX-Launcher-${NEXT}.exe` });
  const home = scenarioHome("self-update-badsum");
  const app = launcherCopy(home);
  const r = await run(home, { action: "update-launcher", exePath: app });
  check("error reported", r.launcherError.length > 0, JSON.stringify(r));
  check(`exe still ${CUR}`, fileVersion(app) === CUR);
});

scenario(`self-update: release says ${NEXT} but the exe is ${CUR}: refused`, async () => {
  publish("Draco/ViceX-Larp", `launcher-v${NEXT}`, [{ name: `ViceX-Launcher-${NEXT}.exe`, data: readFileSync(exe) }]);
  const home = scenarioHome("self-update-wrong-version");
  const app = launcherCopy(home);
  const r = await run(home, { action: "update-launcher", exePath: app });
  check("error reported", r.launcherError.includes("isn't the version"), r.launcherError);
  check("exe unchanged", fileVersion(app) === CUR);
});

scenario("self-update: download breaks halfway, resumed", async () => {
  publish("Draco/ViceX-Larp", `launcher-v${NEXT}`, [{ name: `ViceX-Launcher-${NEXT}.exe`, data: readFileSync(nextExe) }]);
  hub.mode.dropOnce.add(`ViceX-Launcher-${NEXT}.exe`);
  const home = scenarioHome("self-update-interrupted");
  const app = launcherCopy(home);
  await run(home, { action: "update-launcher", exePath: app });
  const afterFile = join(home, "smoke-after.json");
  for (let i = 0; i < 60 && !existsSync(afterFile); i++) await sleep(500);
  await sleep(1500);
  check("resumed", hub.log.some((l) => l.includes("range=bytes=")), hub.log.join(" | "));
  check("updated", fileVersion(app) === NEXT, fileVersion(app));
});

// ---------- Run ----------

mkdirSync(work, { recursive: true });
await new Promise((resolve) => server.listen(0, "127.0.0.1", resolve));
port = server.address().port;
console.log(`Stand-in GTA Hub on ${base()}, scratch ${work}`);
const only = process.env.VICEX_IT_ONLY;
for (const s of scenarios) {
  if (only && !s.name.includes(only)) continue;
  resetHub();
  const before = failures;
  try {
    await s.fn();
  } catch (error) {
    failures++;
    console.log(`    FAIL ${error.message}`);
  }
  console.log(`${failures === before ? "ok  " : "FAIL"} ${s.name}`);
}
server.close();
console.log(`\n${passes} checks passed, ${failures} failed.`);
process.exit(failures === 0 ? 0 : 1);
