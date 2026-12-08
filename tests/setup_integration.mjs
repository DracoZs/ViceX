// End-to-end tests of ViceX-Setup.exe, the one-click installer: the real test
// build (VICEX_TEST_ENDPOINTS), which with VICEX_TEST_HOME set installs into
// that folder (LocalAppData, StartMenu, Desktop) and registers under
// HKCU\Software\ViceX-Test instead of Windows' real Apps list. Nothing touches
// the player's own folders or registry.
//
//   build\build-launcher.bat test
//   build\build-launcher.bat test next
//   build\build-setup.bat test
//   node tests/setup_integration.mjs [scratch folder]
import { execFileSync, spawn, spawnSync } from "node:child_process";
import { copyFileSync, existsSync, mkdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { dirname, join } from "node:path";
import { fileURLToPath } from "node:url";
import { sha256 } from "../tools/lib/zip.mjs";

const root = join(dirname(fileURLToPath(import.meta.url)), "..");
const setupExe = process.env.VICEX_IT_SETUP_EXE || join(root, "build", "test", "ViceX-Setup.exe");
const launcherExe = process.env.VICEX_IT_EXE || join(root, "build", "test", "ViceX.exe");
const nextExe = process.env.VICEX_IT_NEXT_EXE || join(root, "build", "test-next", "ViceX.exe");
const work = process.argv[2] ?? join(tmpdir(), "vicex-setup-it");
const regKey = "HKCU\\Software\\ViceX-Test\\Uninstall\\ViceX";
for (const file of [setupExe, launcherExe, nextExe]) {
  if (!existsSync(file)) {
    console.error(`No ${file}: build the test launcher, the "next" one and the test setup first.`);
    process.exit(1);
  }
}

let passes = 0;
let failures = 0;
function check(name, ok, detail = "") {
  if (ok) {
    passes++;
    console.log(`  ok   ${name}`);
  } else {
    failures++;
    console.log(`  FAIL ${name}${detail ? `: ${detail}` : ""}`);
  }
}
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const fileVersion = (file) =>
  execFileSync("powershell", ["-NoProfile", "-Command", `(Get-Item -LiteralPath '${file}').VersionInfo.FileVersion`], {
    encoding: "utf8",
  }).trim();
const linkTarget = (lnk) =>
  execFileSync("powershell", ["-NoProfile", "-Command", `(New-Object -ComObject WScript.Shell).CreateShortcut('${lnk}').TargetPath`], {
    encoding: "utf8",
  }).trim();
function regValue(name) {
  const r = spawnSync("reg", ["query", regKey, "/v", name], { encoding: "utf8" });
  if (r.status !== 0) return null;
  const line = r.stdout.split(/\r?\n/).find((l) => l.trim().startsWith(name));
  return line ? line.trim().split(/\s{2,}|\t/).slice(2).join(" ").trim() : null;
}
const regExists = () => spawnSync("reg", ["query", regKey], { encoding: "utf8" }).status === 0;

function runSetup(home, args, exePath = setupExe) {
  const r = spawnSync(exePath, args, { env: { ...process.env, VICEX_TEST_HOME: home }, timeout: 60000 });
  return r.status;
}

function layout(home) {
  const folder = join(home, "LocalAppData", "Programs", "ViceX");
  return {
    folder,
    exe: join(folder, "ViceX.exe"),
    uninstaller: join(folder, "Uninstall ViceX.exe"),
    startLink: join(home, "StartMenu", "Programs", "ViceX.lnk"),
    desktopLink: join(home, "Desktop", "ViceX.lnk"),
    data: join(home, "LocalAppData", "ViceX"),
  };
}

async function main() {
  rmSync(work, { recursive: true, force: true });
  spawnSync("reg", ["delete", "HKCU\\Software\\ViceX-Test", "/f"]);
  const home = join(work, "home");
  mkdirSync(home, { recursive: true });
  const l = layout(home);
  const launcherVersion = fileVersion(launcherExe);
  const nextVersion = fileVersion(nextExe);

  // What a player already has: launcher settings and an installed edition.
  mkdirSync(l.data, { recursive: true });
  const settings = '{"welcomed": true, "settings": {"checkOnStart": false}}';
  writeFileSync(join(l.data, "launcher.json"), settings);
  mkdirSync(join(home, "vicex-larp", "vicex"), { recursive: true });
  writeFileSync(join(home, "vicex-larp", "vicex", "settings.ini"), "[menu]\nkey=F5\n");

  console.log("install (quiet)");
  check("setup exit code 0", runSetup(home, ["--quiet", "--no-launch"]) === 0);
  check("ViceX.exe installed", existsSync(l.exe));
  check("installed exe is the setup's launcher, byte for byte",
    existsSync(l.exe) && sha256(readFileSync(l.exe)) === sha256(readFileSync(launcherExe)));
  check("uninstaller in place", existsSync(l.uninstaller));
  check("no leftovers (.new/.old)", !existsSync(`${l.exe}.new`) && !existsSync(`${l.exe}.old`));
  check("Start menu shortcut points at ViceX.exe", existsSync(l.startLink) && linkTarget(l.startLink).toLowerCase() === l.exe.toLowerCase(),
    existsSync(l.startLink) ? linkTarget(l.startLink) : "missing");
  check("desktop shortcut", existsSync(l.desktopLink));
  check("Apps entry: name", regValue("DisplayName") === "ViceX", regValue("DisplayName"));
  check("Apps entry: version", regValue("DisplayVersion") === launcherVersion, regValue("DisplayVersion"));
  check("Apps entry: location", (regValue("InstallLocation") ?? "").toLowerCase() === l.folder.toLowerCase(), regValue("InstallLocation"));
  check("Apps entry: uninstall command", (regValue("UninstallString") ?? "").includes("Uninstall ViceX.exe\" --uninstall"),
    regValue("UninstallString"));
  check("launcher settings untouched", readFileSync(join(l.data, "launcher.json"), "utf8") === settings);
  check("installed edition untouched", existsSync(join(home, "vicex-larp", "vicex", "settings.ini")));

  console.log("the installed launcher knows it's installed");
  {
    const out = join(work, "smoke-installed.json");
    const r = spawnSync(l.exe, ["--smoke-test", out, "--smoke-seconds", "20"], {
      env: { ...process.env, VICEX_TEST_HOME: home, VICEX_TEST_GTAHUB: "http://127.0.0.1:9" },
      timeout: 60000,
    });
    const smoke = existsSync(out) ? JSON.parse(readFileSync(out, "utf8")) : {};
    check("installed launcher ran", r.status === 0 && smoke.launcher === launcherVersion, JSON.stringify({ status: r.status, l: smoke.launcher }));
    check("diagnostics say installed", (smoke.diagnostics ?? "").includes("Installed as: Installed for this user"),
      (smoke.diagnostics ?? "").split("\n").slice(0, 3).join(" | "));
  }

  console.log("after a self-update, the Apps entry follows the new version");
  {
    // What a self-update leaves: the new exe in place of the old one.
    copyFileSync(nextExe, l.exe);
    const out = join(work, "smoke-next.json");
    spawnSync(l.exe, ["--smoke-test", out, "--smoke-seconds", "20"], {
      env: { ...process.env, VICEX_TEST_HOME: home, VICEX_TEST_GTAHUB: "http://127.0.0.1:9" },
      timeout: 60000,
    });
    check(`Apps entry now ${nextVersion}`, regValue("DisplayVersion") === nextVersion, regValue("DisplayVersion"));
  }

  console.log("reinstall over it, without a desktop shortcut");
  // The launcher has run since, and keeps its own launcher.json: compare with that.
  const before = readFileSync(join(l.data, "launcher.json"), "utf8");
  check("the launcher kept the player's settings", JSON.parse(before).settings?.checkOnStart === false, before.slice(0, 120));
  check("setup exit code 0", runSetup(home, ["--quiet", "--no-launch", "--no-desktop"]) === 0);
  check(`back to ${launcherVersion}`, fileVersion(l.exe) === launcherVersion, fileVersion(l.exe));
  check("Apps entry version too", regValue("DisplayVersion") === launcherVersion, regValue("DisplayVersion"));
  check("desktop shortcut removed", !existsSync(l.desktopLink));
  check("Start menu shortcut kept", existsSync(l.startLink));
  check("settings untouched by the setup", readFileSync(join(l.data, "launcher.json"), "utf8") === before);

  console.log("a running launcher is closed first");
  {
    const child = spawn(l.exe, [], { env: { ...process.env, VICEX_TEST_HOME: home, VICEX_TEST_GTAHUB: "http://127.0.0.1:9" } });
    let exited = false;
    child.on("exit", () => (exited = true));
    await sleep(3000);
    check("launcher window is up", !exited);
    check("setup exit code 0", runSetup(home, ["--quiet", "--no-launch"]) === 0);
    await sleep(500);
    check("the running launcher closed", exited);
    if (!exited) child.kill();
  }

  console.log("a ViceX.lnk of the player's own stays");
  {
    // A shortcut with our name that points elsewhere isn't ours.
    mkdirSync(join(home, "Desktop"), { recursive: true });
    execFileSync("powershell", ["-NoProfile", "-Command",
      `$s=(New-Object -ComObject WScript.Shell).CreateShortcut('${l.desktopLink}'); $s.TargetPath='C:\\Windows\\notepad.exe'; $s.Save()`]);
  }

  console.log("uninstall (quiet), keeping settings");
  writeFileSync(join(l.folder, "my-notes.txt"), "the player's own file");
  check("uninstall exit code 0", runSetup(home, ["--uninstall", "--quiet"], l.uninstaller) === 0);
  check("ViceX.exe removed", !existsSync(l.exe));
  check("Start menu shortcut removed", !existsSync(l.startLink));
  check("the player's own ViceX.lnk kept", existsSync(l.desktopLink));
  check("Apps entry removed", !regExists());
  check("settings kept", existsSync(join(l.data, "launcher.json")));
  check("installed edition kept", existsSync(join(home, "vicex-larp", "vicex", "settings.ini")));
  await sleep(7000);
  check("uninstaller deleted itself", !existsSync(l.uninstaller));
  check("the player's file in the folder kept (and so the folder)", existsSync(join(l.folder, "my-notes.txt")));

  console.log("install again, then uninstall with --remove-data");
  rmSync(l.desktopLink, { force: true });
  rmSync(join(l.folder, "my-notes.txt"), { force: true });
  check("setup exit code 0", runSetup(home, ["--quiet", "--no-launch"]) === 0);
  check("uninstall exit code 0", runSetup(home, ["--uninstall", "--quiet", "--remove-data"], l.uninstaller) === 0);
  await sleep(7000);
  check("install folder gone", !existsSync(l.folder));
  check("launcher settings removed", !existsSync(l.data));
  check("installed edition still kept", existsSync(join(home, "vicex-larp", "vicex", "settings.ini")));
  check("desktop shortcut removed", !existsSync(l.desktopLink));

  console.log("install and uninstall through their windows (clicks sent to the window)");
  {
    const env = { ...process.env, VICEX_TEST_HOME: home };
    const win = (args) =>
      spawnSync("powershell", ["-NoProfile", "-ExecutionPolicy", "Bypass", "-File", join(root, "tests", "window.ps1"), ...args], {
        encoding: "utf8",
      }).stdout.trim();
    const waitWindow = async () => {
      for (let i = 0; i < 30; i++) {
        if (win(["-Action", "exists", "-Class", "ViceX.Setup"]) === "window") return true;
        await sleep(200);
      }
      return false;
    };
    const setup = spawn(setupExe, [], { env });
    let setupExit = null;
    setup.on("exit", (code) => (setupExit = code));
    check("setup window opens", await waitWindow());
    await sleep(600);
    win(["-Action", "click", "-Class", "ViceX.Setup", "-X", "340", "-Y", "372"]); // "Open ViceX when it's done": off
    win(["-Action", "click", "-Class", "ViceX.Setup", "-X", "539", "-Y", "451"]); // Install
    await sleep(4500);
    check("installed from the window", existsSync(l.exe) && regExists());
    win(["-Action", "click", "-Class", "ViceX.Setup", "-X", "382", "-Y", "451"]); // Close
    await sleep(800);
    check("setup window closed with 0", setupExit === 0, String(setupExit));

    const uninstaller = spawn(l.uninstaller, ["--uninstall"], { env });
    let uninstallExit = null;
    uninstaller.on("exit", (code) => (uninstallExit = code));
    check("uninstall window opens", await waitWindow());
    await sleep(600);
    win(["-Action", "click", "-Class", "ViceX.Setup", "-X", "539", "-Y", "451"]); // Uninstall
    await sleep(3000);
    check("removed from the window", !existsSync(l.exe) && !regExists());
    await sleep(3000); // left open a while: the uninstaller must still go once it's closed
    win(["-Action", "click", "-Class", "ViceX.Setup", "-X", "539", "-Y", "451"]); // Close
    await sleep(8000);
    check("uninstall window closed with 0", uninstallExit === 0, String(uninstallExit));
    check("uninstaller deleted itself after its window closed", !existsSync(l.uninstaller));
    check("install folder gone", !existsSync(l.folder));
  }

  spawnSync("reg", ["delete", "HKCU\\Software\\ViceX-Test", "/f"]);
  console.log(`\n${passes} passed, ${failures} failed`);
  process.exit(failures ? 1 : 0);
}

main().catch((e) => {
  console.error(e);
  process.exit(1);
});
