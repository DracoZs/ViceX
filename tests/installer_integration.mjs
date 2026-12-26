// End-to-end tests of the .bat install: installer\install.bat and update.bat, the real files, run by cmd.exe
// as a player would run them, against stand-in folders of each game build, stand-in payloads made here and
// release zips packed by tools/make-release-zip.mjs from a stand-in build, offered by a local release list. The test hooks
// (VICEX_INSTALLER_HOME, VICEX_TEST_LOCALAPPDATA, VICEX_TEST_SEARCH, VICEX_UPDATE_FEED) keep it inside the
// test folder: no running games, no old launcher state, no VODKA settings, no registry and no network.
//
//   node tests/installer_integration.mjs [scratch folder]
//
// The scratch folder gets an "installer-it" folder, which is emptied first; nothing else in it is touched.
import { execFileSync, spawn, spawnSync } from "node:child_process";
import { copyFileSync, existsSync, mkdirSync, readFileSync, readdirSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { dirname, join } from "node:path";
import { fileURLToPath } from "node:url";
import { sha256 } from "../tools/lib/zip.mjs";

const root = join(dirname(fileURLToPath(import.meta.url)), "..");
const bat = join(root, "installer", "install.bat");
const work = join(process.argv[2] ?? tmpdir(), "installer-it");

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
const read = (file) => (existsSync(file) ? readFileSync(file, "utf8") : "");

// A payload: mods\vicex.dll and mods\vicex\..., with its SHA256SUMS.txt, version `version`.
function makePayload(dir, version, extra = {}) {
  rmSync(dir, { recursive: true, force: true });
  const mods = join(dir, "mods");
  const files = {
    "vicex.dll": `loader ${version}`,
    "vicex\\vicex_core.dll": `core ${version}`,
    "vicex\\build.json": JSON.stringify({ product: "larp", version }),
    "vicex\\lang\\en.txt": `english ${version}`,
    ...extra,
  };
  const sums = [];
  for (const [rel, text] of Object.entries(files)) {
    const file = join(mods, rel);
    mkdirSync(dirname(file), { recursive: true });
    writeFileSync(file, text);
    sums.push(`${sha256(Buffer.from(text))}  ${rel}`);
  }
  writeFileSync(join(mods, "vicex", "SHA256SUMS.txt"), sums.join("\r\n") + "\r\n");
  copyFileSync(bat, join(dir, "install.bat"));
  return dir;
}

const home = join(work, "home");
const local = join(work, "local");
const games = join(work, "games");
const feed = join(work, "releases.json");
// Started from PowerShell 7, the .bat files inherit a PSModulePath whose first modules are PowerShell 7's, which
// Windows PowerShell 5.1 loads with its own DLL, which has no Get-FileHash. Every run here gets one like it.
const ps7Modules = join(work, "ps7-modules");
function run(zip, args, input = "", bat = "install.bat") {
  const r = spawnSync("cmd.exe", ["/d", "/s", "/c", `""${join(zip, bat)}" ${args}"`], {
    env: { ...process.env, VICEX_INSTALLER_HOME: home, VICEX_TEST_LOCALAPPDATA: local, VICEX_TEST_SEARCH: games,
           VICEX_UPDATE_FEED: feed, PSModulePath: `${ps7Modules};${process.env.PSModulePath ?? ""}` },
    input,
    encoding: "utf8",
    windowsVerbatimArguments: true,
    timeout: 120000,
  });
  return { code: r.status, out: (r.stdout ?? "") + (r.stderr ?? "") };
}
const installs = () => read(join(home, "installs.txt"));
const backups = (game) => {
  const dir = join(game, "ViceX-backup");
  return existsSync(dir) ? readdirSync(dir).sort() : [];
};

rmSync(work, { recursive: true, force: true });
mkdirSync(join(ps7Modules, "Microsoft.PowerShell.Utility"), { recursive: true });
// Every command of that module the two files use: one left out would be found in 5.1's own module, which loads it.
const ps7Commands = [
  "Get-FileHash", "ConvertFrom-Json", "Get-Date", "Invoke-WebRequest", "New-Object",
  "Select-Object", "Sort-Object", "Start-Sleep", "Write-Host", "Write-Output"];
writeFileSync(join(ps7Modules, "Microsoft.PowerShell.Utility", "Microsoft.PowerShell.Utility.psd1"),
  "@{ ModuleVersion = '7.0.0.0'; GUID = '1da87e53-152b-403e-98dc-74d7b4d63d59'; PowerShellVersion = '3.0'; "
  + `CompatiblePSEditions = @('Core'); CmdletsToExport = @(${ps7Commands.map((c) => `'${c}'`).join(", ")}); `
  + "NestedModules = @('Microsoft.PowerShell.Commands.Utility.dll') }\n");
const vodka = join(games, "vodka");
const larp = join(games, "larp");
const darnerExe = join(games, "darner");
const darnerHome = join(local, "darner");
mkdirSync(vodka, { recursive: true });
writeFileSync(join(vodka, "vodka.exe"), "x");
mkdirSync(join(larp, "bin"), { recursive: true });
writeFileSync(join(larp, "bin", "larp.exe"), "x");
mkdirSync(darnerExe, { recursive: true });
writeFileSync(join(darnerExe, "darner.exe"), "x");
mkdirSync(darnerHome, { recursive: true });
writeFileSync(join(darnerHome, "darner-settings.txt"), "DARNER_FPS=144\nDARNER_MODS=0\n");

const v1 = makePayload(join(work, "zip-1"), "1.0.0", { "vicex\\old-only.txt": "gone in 2.0.0" });
const v2 = makePayload(join(work, "zip-2"), "2.0.0");

console.log("Installing");
let r = run(v1, "vodka /y /nopause");
const vmods = join(vodka, "mods");
check("vodka: exit 0", r.code === 0, r.out);
check("vodka: files in place", read(join(vmods, "vicex", "vicex_core.dll")) === "core 1.0.0" && read(join(vmods, "vicex.dll")) === "loader 1.0.0");
check("vodka: remembered", installs().includes(`vodka|${vmods}|1.0.0`), installs());
check("vodka: no backup the first time", backups(vodka).length === 0);

writeFileSync(join(vmods, "vicex", "settings.ini"), "menu.style=3\n");
// What the player made with ViceX, beside its own files.
const made = [["addons", "mine.txt"], ["pictures", "garage-1.jpg"], ["scene-2.txt"], ["names.txt"]];
for (const file of made) {
  mkdirSync(dirname(join(vmods, "vicex", ...file)), { recursive: true });
  writeFileSync(join(vmods, "vicex", ...file), "the player's");
}
r = run(v2, `"${join(vodka, "vodka.exe")}" /y /nopause`);
check("update by the exe's path: exit 0", r.code === 0, r.out);
check("update: new files", read(join(vmods, "vicex", "vicex_core.dll")) === "core 2.0.0");
check("update: options kept", read(join(vmods, "vicex", "settings.ini")) === "menu.style=3\n");
check("update: own add-ons, pictures, scenes and names kept", made.every((f) => existsSync(join(vmods, "vicex", ...f)) && read(join(vmods, "vicex", ...f)) === "the player's"));
check("update: a file 2.0.0 hasn't is taken out", !existsSync(join(vmods, "vicex", "old-only.txt")));
check("update: old version saved", backups(vodka).length === 1 && read(join(vodka, "ViceX-backup", backups(vodka)[0], "vicex", "vicex_core.dll")) === "core 1.0.0");
check("update: remembered once", installs().split(/\r?\n/).filter((l) => l.startsWith("vodka|")).length === 1 && installs().includes("|2.0.0"), installs());

r = run(v2, "/list");
check("/list prints the install", r.out.includes(`vodka|${vmods}|2.0.0`), r.out);

console.log("Restore and remove");
r = run(v2, "vodka /restore /y /nopause");
check("/restore: exit 0", r.code === 0, r.out);
check("/restore: 1.0.0 is back", read(join(vmods, "vicex", "vicex_core.dll")) === "core 1.0.0" && existsSync(join(vmods, "vicex", "old-only.txt")));
check("/restore: options kept", read(join(vmods, "vicex", "settings.ini")) === "menu.style=3\n");
r = run(v2, "vodka /remove /y /nopause");
check("/remove: exit 0", r.code === 0, r.out);
check("/remove: gone", !existsSync(join(vmods, "vicex.dll")) && !existsSync(join(vmods, "vicex")));
check("/remove: forgotten", !installs().includes("vodka|"), installs());
const last = backups(vodka).at(-1);
check("/remove: options saved", read(join(vodka, "ViceX-backup", last, "vicex", "settings.ini")) === "menu.style=3\n");
check("only the last 3 backups are kept", backups(vodka).length <= 3, backups(vodka).join(", "));

console.log("larp and darner");
r = run(v2, `"${join(larp, "bin", "larp.exe")}" /y /nopause`);
check("larp by bin\\larp.exe: mods beside bin", r.code === 0 && read(join(larp, "mods", "vicex", "vicex_core.dll")) === "core 2.0.0", r.out);
r = run(v2, `"${darnerExe}" /y /nopause`);
const settings = read(join(darnerHome, "darner-settings.txt"));
check("darner by darner.exe's folder: into darner's home", r.code === 0 && read(join(darnerHome, "mods", "vicex", "vicex_core.dll")) === "core 2.0.0", r.out);
check("darner: DARNER_MODS=1 once, other lines kept", settings.includes("DARNER_FPS=144") && settings.match(/DARNER_MODS=/g)?.length === 1 && settings.includes("DARNER_MODS=1"), settings);
check("darner: old settings saved", backups(darnerHome).some((b) => read(join(darnerHome, "ViceX-backup", b, "darner-settings.txt")).includes("DARNER_MODS=0")));
check("darner: nothing in darner.exe's folder", !existsSync(join(darnerExe, "mods")));

console.log("Tequila, DarlingLucia and victory-bogdy");
const put = (file, text = "x") => { mkdirSync(dirname(file), { recursive: true }); writeFileSync(file, text); };
const core = (mods) => read(join(mods, "vicex", "vicex_core.dll"));
const teq = join(games, "TEQUILA");
put(join(teq, "runner", "bin", "tequila.exe"));
r = run(v2, "tequila /y /nopause");
check("Tequila found by itself: mods beside bin", r.code === 0 && core(join(teq, "runner", "mods")) === "core 2.0.0", r.out);
r = run(v1, `"${join(teq, "runner", "bin", "tequila.exe")}" /y /nopause`);
check("Tequila by its exe: the same folder", r.code === 0 && core(join(teq, "runner", "mods")) === "core 1.0.0" && !existsSync(join(teq, "runner", "bin", "mods")), r.out);
r = run(v2, `"${join(teq, "runner", "mods")}" /y /nopause`);
check("Tequila by its mods folder, as update.bat names it", r.code === 0 && core(join(teq, "runner", "mods")) === "core 2.0.0", r.out);

const portable = join(work, "lucia-portable");
put(join(portable, "bin", "DarlingLucia.exe"));
r = run(v2, `"${join(portable, "bin")}" /y /nopause`);
check("DarlingLucia without its launcher: mods beside bin", r.code === 0 && core(join(portable, "mods")) === "core 2.0.0", r.out);
r = run(v2, `"${join(portable, "mods")}" /remove /y /nopause`);
check("DarlingLucia: taken out of that folder by its name", r.code === 0 && !existsSync(join(portable, "mods", "vicex.dll")), r.out);
const lucia = join(local, "DarlingLucia");
const luciaSettings = join(lucia, "launcher-settings.json");
const luciaText = '{\n  "runtimeExe": "C:\\\\x\\\\DarlingLucia.exe",\n  "dataDir": "",\n  "allowNativeMods": false,\n  "note": "\u00e1"\n}';
put(luciaSettings, luciaText);
r = run(v2, "darlinglucia /y /nopause");
check("DarlingLucia: into its launcher's Mods folder", r.code === 0 && core(join(lucia, "Mods")) === "core 2.0.0", r.out);
check("DarlingLucia: mods allowed, nothing else changed, and it says so", read(luciaSettings) === luciaText.replace("false", "true") && r.out.includes("allowNativeMods"), read(luciaSettings));
check("DarlingLucia: old settings saved", backups(lucia).some((b) => read(join(lucia, "ViceX-backup", b, "launcher-settings.json")) === luciaText));
r = run(v2, `"${join(portable, "bin", "DarlingLucia.exe")}" /y /nopause`);
check("DarlingLucia by its exe, with a launcher: its Mods folder, already allowed", r.code === 0 && r.out.includes("loads mods already") && r.out.includes(lucia), r.out);
r = run(v2, "darlinglucia /remove /y /nopause");
check("DarlingLucia: /remove", r.code === 0 && !existsSync(join(lucia, "Mods", "vicex.dll")), r.out);
const luciaData = join(work, "lucia-data");
mkdirSync(luciaData, { recursive: true });
put(luciaSettings, JSON.stringify({ dataDir: luciaData, allowNativeMods: false }));
r = run(v2, "darlinglucia /y /nopause");
check("DarlingLucia with a data folder of its own: that one's Mods", r.code === 0 && core(join(luciaData, "Mods")) === "core 2.0.0" && JSON.parse(read(luciaSettings)).allowNativeMods === true, r.out);
const bare = JSON.stringify({ dataDir: luciaData });
put(luciaSettings, bare);
r = run(v2, "darlinglucia /y /nopause");
check("DarlingLucia without the setting: says what to write", r.code === 0 && r.out.includes('"allowNativeMods": true') && read(luciaSettings) === bare, r.out);

const versions = join(local, "VIctoryBogdy", "launcher", "versions");
put(join(versions, "v2.5.0", "victory-amd.exe"));
r = run(v2, "bogdy /y /nopause");
check("victory-bogdy: mods beside victory-amd.exe, and what an update does", r.code === 0 && core(join(versions, "v2.5.0", "mods")) === "core 2.0.0" && r.out.includes("after it updates"), r.out);
put(join(versions, "v2.6.0", "victory-amd.exe"));
r = run(v2, "bogdy /y /nopause");
check("victory-bogdy with two versions: /y asks for one", r.code === 1 && r.out.includes("v2.5.0") && r.out.includes("v2.6.0") && !existsSync(join(versions, "v2.6.0", "mods")), r.out);
r = run(v2, "/nopause", "5\n2\n");
check("menu: 5, then the second one", r.code === 0 && r.out.includes("Installed"), r.out);
r = run(v2, "/list");
check("/list prints them all", ["tequila|", "darlinglucia|", "bogdy|"].every((b) => r.out.includes(b)), r.out);

console.log("Asking");
r = run(v1, "/nopause", "1\nY\n");
check("menu: 1 then Y installs into larp", r.code === 0 && read(join(larp, "mods", "vicex", "vicex_core.dll")) === "core 1.0.0" && r.out.includes("[1] LarpCity or LarpMoreBetter") && r.out.includes("into LarpCity:"), r.out);
check("menu: VODKA isn't offered", !r.out.includes("VODKA"), r.out);
writeFileSync(join(larp, "lmb.toml"), "");
// A build with only a program for one kind of processor, as larp-dilih's larp-v3.exe.
const flavour = join(games, "dilih");
mkdirSync(join(flavour, "bin"), { recursive: true });
writeFileSync(join(flavour, "bin", "larp-v3.exe"), "x");
r = run(v1, `"${join(flavour, "bin", "larp-v3.exe")}" /y /nopause`);
check("a build with only larp-v3.exe is larp", r.code === 0 && read(join(flavour, "mods", "vicex", "vicex_core.dll")) === "core 1.0.0", r.out);
r = run(v1, "/list");
check("and it's found without giving its folder", r.out.includes(`larp|${flavour}`) || r.out.includes(flavour), r.out);
r = run(v1, `"${flavour}" /remove /y /nopause`);
rmSync(flavour, { recursive: true, force: true });
r = run(v2, "/nopause", "1\nY\n");
check("menu: 1 calls LarpMoreBetter by its name", r.code === 0 && r.out.includes("into LarpMoreBetter:"), r.out);
r = run(v2, "/nopause", `7\n${join(vodka, "vodka.exe")}\nY\n`);
check("menu: 7 and vodka.exe still installs there", r.code === 0 && read(join(vmods, "vicex", "vicex_core.dll")) === "core 2.0.0", r.out);
r = run(v2, "/nopause", "7\n" + join(work, "nowhere") + "\n" + join(larp, "bin") + "\nY\n");
check("menu: 7, a wrong folder, then larp's bin folder", r.code === 0 && r.out.includes("doesn't exist"), r.out);
r = run(v2, "/nopause", "Q\n");
check("menu: Q changes nothing", r.code === 0 && r.out.includes("Nothing was changed"), r.out);
r = run(v2, "/y /nopause");
check("/y with several builds found asks for one and stops", r.code === 1 && r.out.includes("Found more than one"), r.out);

console.log("Errors");
const bad = makePayload(join(work, "zip-bad"), "3.0.0");
writeFileSync(join(bad, "mods", "vicex", "vicex_core.dll"), "changed");
r = run(bad, "vodka /y /nopause");
check("a damaged zip installs nothing", r.code === 1 && r.out.includes("damaged") && read(join(vmods, "vicex", "vicex_core.dll")) === "core 2.0.0", r.out);
const empty = join(work, "zip-empty");
mkdirSync(empty, { recursive: true });
copyFileSync(bat, join(empty, "install.bat"));
r = run(empty, "vodka /y /nopause");
check("install.bat without its mods folder says to extract the zip", r.code === 1 && r.out.includes("Extract the whole zip"), r.out);
r = run(v2, `"${join(work, "games")}" /y /nopause`);
check("a folder that isn't a build", r.code === 1 && r.out.includes("isn't a game build's folder"), r.out);

// The game keeps vicex.dll open while it runs: held open here by another process.
const holder = spawn("powershell.exe", ["-NoProfile", "-Command",
  `$s=[IO.File]::Open('${join(vmods, "vicex.dll")}','Open','ReadWrite','None'); 'held'; Start-Sleep 60`], { stdio: ["ignore", "pipe", "ignore"] });
await new Promise((ok) => holder.stdout.once("data", ok));
r = run(v1, "vodka /y /nopause");
holder.kill();
check("vicex.dll in use: nothing changed", r.code === 1 && r.out.includes("close the game first") && read(join(vmods, "vicex", "vicex_core.dll")) === "core 2.0.0", r.out);

console.log("The release zip");
// A stand-in build folder, as CMake leaves it, packed by the real tool.
const build = join(work, "build");
for (const [rel, text] of [["vicex.dll", "loader"], ["vicex/vicex_core.dll", "core"], ["vicex/menu-header.png", "png"],
  ["vicex/menu-header-obsidian.png", "png"], ["vicex/ui-mark.png", "png"], ["vicex/settings.ini", "a player's"]]) {
  mkdirSync(dirname(join(build, rel)), { recursive: true });
  writeFileSync(join(build, rel), `${text} ${rel}`);
}
const releases = join(work, "releases");
function pack(version) {
  const zipFile = join(releases, `ViceX-${version}.zip`);
  execFileSync(process.execPath, [join(root, "tools", "make-release-zip.mjs"), build, zipFile, "--product", "larp", "--version", version]);
  return zipFile;
}
// The test's own call to 5.1 mustn't get PowerShell 7's modules either, when CI runs this from it.
const ownModules = Object.fromEntries(Object.entries(process.env).filter(([name]) => name.toLowerCase() !== "psmodulepath"));
const zip310 = pack("3.1.0");
const unpacked = join(work, "unpacked-3.1.0");
execFileSync("powershell.exe", ["-NoProfile", "-Command", `Expand-Archive -LiteralPath '${zip310}' -DestinationPath '${unpacked}'`], { env: ownModules });
check("zip: install.bat, update.bat, restore-save.bat and INSTALL.txt at the top", ["install.bat", "update.bat", "restore-save.bat", "INSTALL.txt"].every((f) => existsSync(join(unpacked, f))));
check("zip: the mod under mods", existsSync(join(unpacked, "mods", "vicex.dll")) && existsSync(join(unpacked, "mods", "vicex", "SHA256SUMS.txt")));
check("zip: version 3.1.0 in build.json", JSON.parse(read(join(unpacked, "mods", "vicex", "build.json"))).version === "3.1.0");
{
  const plain = (file) => readFileSync(file, "utf8").replace(/\r\n/g, "\n").trim();
  const terms = plain(join(unpacked, "mods", "vicex", "TERMS.txt"));
  const repo = join(dirname(fileURLToPath(import.meta.url)), "..");
  check("zip: TERMS.txt has the license and the third-party notices", ["LICENSE", "THIRD-PARTY.txt"].every((f) => terms.includes(plain(join(repo, f)))));
}
check("zip: no player files", !existsSync(join(unpacked, "mods", "vicex", "settings.ini")));
check("zip: the ready-made add-ons", existsSync(join(unpacked, "mods", "vicex", "addons", "safety-net.txt")));
check("zip: restore-save.bat beside the mod too", existsSync(join(unpacked, "mods", "vicex", "restore-save.bat")));
check("zip: every .bat is CRLF throughout", ["install.bat", "update.bat", "restore-save.bat"].every((f) => !/[^\r]\n/.test(read(join(unpacked, f)))));

console.log("update.bat");
const banner = (name) => read(join(root, "installer", name)).match(/# ---- The banner[^]*?\n# Until a key is pressed[^]*?\n}\r?\n/)?.[0];
check("the same banner as install.bat's", banner("install.bat") !== undefined && banner("install.bat") === banner("update.bat"));
const updater = join(work, "updater");
mkdirSync(updater, { recursive: true });
copyFileSync(join(root, "installer", "update.bat"), join(updater, "update.bat"));
const asset = (file) => ({ name: file.split(/[\\/]/).pop(), size: readFileSync(file).length, browser_download_url: file });
function publish(zipFile, sumsText) {
  const sums = join(releases, "SHA256SUMS.txt");
  writeFileSync(sums, sumsText ?? `${sha256(readFileSync(zipFile))}  ${zipFile.split(/[\\/]/).pop()}\n`);
  const beta = pack("9.0.0-beta.1");
  writeFileSync(feed, JSON.stringify([
    { tag_name: "launcher-v2.2.0", name: "ViceX Launcher 2.2.0", draft: false, prerelease: false, assets: [asset(sums)] },
    { tag_name: "v9.0.0-beta.1", name: "beta", draft: false, prerelease: true, assets: [asset(beta), asset(sums)] },
    { tag_name: "v3.1.0", name: "ViceX 3.1.0", draft: false, prerelease: false, assets: [asset(zipFile), asset(sums)] },
    { tag_name: "v1.2.0", name: "ViceX 1.2.0", draft: false, prerelease: false, assets: [asset(sums)] },
  ]));
}
publish(zip310);
const vodkaVersion = () => JSON.parse(read(join(vmods, "vicex", "build.json")) || "{}").version;
r = run(updater, "/check /nopause", "", "update.bat");
check("/check: 3.1.0, a beta not counted, nothing changed", r.code === 0 && r.out.includes("Latest ViceX: 3.1.0") && r.out.includes("can be updated") && vodkaVersion() === "2.0.0", r.out);
r = run(updater, "/nopause", "N\n", "update.bat");
check("N: nothing downloaded or changed", r.code === 0 && r.out.includes("Nothing was downloaded") && vodkaVersion() === "2.0.0", r.out);
writeFileSync(join(vmods, "vicex", "settings.ini"), "menu.style=2\n");
r = run(updater, "/nopause", "Y\n", "update.bat");
check("Y: every build updated to 3.1.0", r.code === 0 && vodkaVersion() === "3.1.0" && !/\|2\.0\.0/.test(installs()), r.out + installs());
check("Y: options kept", read(join(vmods, "vicex", "settings.ini")) === "menu.style=2\n");
r = run(updater, "/nopause", "", "update.bat");
check("up to date: nothing to do", r.code === 0 && r.out.includes("Nothing to do"), r.out);
r = run(updater, "/check /beta /nopause", "", "update.bat");
check("/beta counts the beta", r.out.includes("Latest ViceX: 9.0.0-beta.1"), r.out);
r = run(v2, "vodka /y /nopause");
publish(zip310, `${"0".repeat(64)}  ViceX-3.1.0.zip\n`);
r = run(updater, "/y /nopause", "", "update.bat");
check("a download that doesn't match SHA256SUMS installs nothing", r.code === 1 && r.out.includes("doesn't match") && vodkaVersion() === "2.0.0", r.out);

// vodka-continued: VODKA under another name, with only its own program in the folder.
const continued = join(work, "continued");
mkdirSync(continued, { recursive: true });
writeFileSync(join(continued, "vodka-continued.exe"), "x");
r = run(v2, `"${continued}" /y /nopause`);
check("vodka-continued is known by its name", r.code === 0 && r.out.includes("into vodka-continued:") && read(join(continued, "mods", "vicex", "vicex_core.dll")) === "core 2.0.0", r.out);

// Its setup puts it in %LOCALAPPDATA%\Vodka Continued, where the look through the usual folders doesn't go.
r = run(v2, `"${continued}" /remove /y /nopause`);
rmSync(vodka, { recursive: true, force: true });
const setup = join(local, "Vodka Continued");
mkdirSync(setup, { recursive: true });
writeFileSync(join(setup, "vodka-continued.exe"), "x");
r = run(v2, "/nopause", "6\nY\n");
check("menu: 6 finds vodka-continued where its setup puts it", r.code === 0 && r.out.includes("[6] vodka-continued") && r.out.includes("Found vodka-continued:") && read(join(setup, "mods", "vicex", "vicex_core.dll")) === "core 2.0.0", r.out);
r = run(v2, "/list");
check("/list prints it", r.out.includes(`vodka|${join(setup, "mods")}|2.0.0`), r.out);

console.log(`\n${passes} passed, ${failures} failed`);
process.exit(failures ? 1 : 0);
