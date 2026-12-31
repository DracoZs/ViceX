// installer\restore-save.bat with stand-in saves and copies:
//   node tests/restore_save.mjs <scratch folder>
// It works in the scratch folder's "restore-it" subfolder, which it empties first.
import { spawnSync, spawn } from "node:child_process";
import { existsSync, mkdirSync, readdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";

if (!process.argv[2]) throw new Error("usage: node tests/restore_save.mjs <scratch folder>");
const root = join(dirname(fileURLToPath(import.meta.url)), "..");
const work = join(resolve(process.argv[2]), "restore-it");
rmSync(work, { recursive: true, force: true });
const home = join(work, "state");
const bat = join(root, "installer", "restore-save.bat");
let passes = 0, failures = 0;
const check = (what, ok, detail = "") => {
  if (ok) passes++; else failures++;
  console.log(`  ${ok ? "ok  " : "FAIL"} ${what}${ok ? "" : `\n${detail}`}`);
};
const put = (file, text) => { mkdirSync(dirname(file), { recursive: true }); writeFileSync(file, text); };
const read = (file) => (existsSync(file) ? readFileSync(file, "utf8") : "");
const run = (args, input = "") => {
  const r = spawnSync("cmd.exe", ["/d", "/s", "/c", `""${bat}" ${args}"`], { env: { ...process.env, VICEX_INSTALLER_HOME: home },
    input, encoding: "utf8", windowsVerbatimArguments: true, timeout: 60000 });
  return { code: r.status, out: (r.stdout ?? "") + (r.stderr ?? "") };
};

// A folder with a space and an accent, like a user's own.
const saves = join(work, "Mis jüegos", "data", "7952987A", "saves");
const slot = join(saves, "0009", "SARC0015~1");
const copies = join(home, "save-copies", "vodka");
const copy = (name, files, from = saves) => {
  let bytes = 0;
  for (const [rel, text] of Object.entries(files)) { put(join(copies, name, "saves", rel), text); bytes += Buffer.byteLength(text); }
  put(join(copies, name, "copy.txt"), `made=${name}\r\nwhy=start\r\nfiles=${Object.keys(files).length}\r\nbytes=${bytes}\r\nfrom=${from}\r\n`);
};
const names = () => readdirSync(copies).sort();
const before = () => names().filter((n) => n.endsWith("-before-restore"));

let r = run("/nopause");
check("no copies: says so", r.code === 1 && r.out.includes("There are no copies"), r.out);
put(join(slot, "v9", "0"), "today");
copy("2026-12-20_100000-start", { "0009/SARC0015~1/v3/0": "day 20", "0009/Player~2/v1/0": "player" });
copy("2026-12-21_100000-before-change", { "0009/SARC0015~1/v5/0": "day 21" });
mkdirSync(join(copies, "2026-12-21_110000-start.part", "saves"), { recursive: true });

r = run("/list");
check("/list: both, the newest first, not the unfinished one", r.code === 0 && r.out.trim().split(/\r?\n/).join() ===
  "vodka|2026-12-21_100000-before-change|1|6,vodka|2026-12-20_100000-start|2|12", r.out);
r = run("/nopause", "Q\n");
check("Q changes nothing", r.code === 0 && read(join(slot, "v9", "0")) === "today" && before().length === 0, r.out);
r = run("/nopause", "2\nN\n");
check("N changes nothing", r.code === 0 && r.out.includes("Nothing was changed") && read(join(slot, "v9", "0")) === "today", r.out);
r = run("/y /nopause");
check("/y without a copy stops", r.code === 1 && read(join(slot, "v9", "0")) === "today", r.out);

r = run("/nopause", "7\n2\nY\n");
check("2 then Y: that copy is in place, whole", r.code === 0 && read(join(slot, "v3", "0")) === "day 20" && read(join(saves, "0009", "Player~2", "v1", "0")) === "player", r.out);
check("what was newer is out of the way", !existsSync(join(slot, "v9")));
check("the saves it replaced are a copy", before().length === 1 && read(join(copies, before()[0], "saves", "0009", "SARC0015~1", "v9", "0")) === "today");
check("nothing left over", readdirSync(dirname(saves)).join() === "saves");
check("the copy used is still there", read(join(copies, "2026-12-20_100000-start", "saves", "0009", "SARC0015~1", "v3", "0")) === "day 20");
r = run(`vodka ${before()[0]} /y /nopause`);
check("and back again, by name", r.code === 0 && read(join(slot, "v9", "0")) === "today" && !existsSync(join(slot, "v3")) && before().length === 2, r.out);

// A copy that lost a file.
rmSync(join(copies, "2026-12-20_100000-start", "saves", "0009", "Player~2"), { recursive: true });
r = run("vodka 2026-12-20_100000-start /y /nopause");
check("a copy that isn't whole changes nothing", r.code === 1 && r.out.includes("isn't whole") && read(join(slot, "v9", "0")) === "today" && before().length === 2, r.out);
// A note that points somewhere else.
copy("2026-12-19_100000-start", { a: "x" }, join(work, "elsewhere"));
r = run("vodka 2026-12-19_100000-start /y /nopause");
check("only ever writes a saves folder", r.code === 1 && !existsSync(join(work, "elsewhere")), r.out);
copy("2026-12-18_100000-start", { a: "x" }, `${saves}\\..\\..\\saves`);
r = run("vodka 2026-12-18_100000-start /y /nopause");
check("and no path with .. in it", r.code === 1 && read(join(slot, "v9", "0")) === "today", r.out);

// A save file held open: the folder can't be moved, so all stays.
const holder = spawn("powershell.exe", ["-NoProfile", "-Command",
  `$s=[IO.File]::Open('${join(slot, "v9", "0")}','Open','Read','Read'); 'held'; Start-Sleep 60`], { stdio: ["ignore", "pipe", "ignore"] });
await new Promise((ok) => holder.stdout.once("data", ok));
r = run("vodka 2026-12-21_100000-before-change /y /nopause");
holder.kill();
check("a save in use: the saves stay", r.code === 1 && r.out.includes("still in place") && read(join(slot, "v9", "0")) === "today" && readdirSync(dirname(saves)).join() === "saves", r.out);

// Cut off between the two renames last time.
await new Promise((ok) => setTimeout(ok, 500));
const { renameSync } = await import("node:fs");
renameSync(saves, `${saves}.vicex-old`);
r = run("vodka 2026-12-21_100000-before-change /y /nopause");
const last = before().at(-1);
check("after a run cut off halfway: the set-aside saves are copied first", r.code === 0 && read(join(slot, "v5", "0")) === "day 21" &&
  read(join(copies, last, "saves", "0009", "SARC0015~1", "v9", "0")) === "today" && readdirSync(dirname(saves)).join() === "saves", r.out);

// Suspect 3.0's launcher renamed the folder these saves were in: they go back to where the game reads them now.
const suspectSaves = join(work, "Suspect", "data", "7952987A", "saves");
const noted = join(home, "save-copies", "suspect", "2026-12-20_100000-start");
put(join(suspectSaves, "0009", "0"), "today");
put(join(noted, "saves", "0009", "0"), "day 20");
put(join(noted, "copy.txt"), `made=x\r\nwhy=start\r\nfiles=1\r\nbytes=6\r\nfrom=${suspectSaves.replace("\\Suspect\\", "\\VIctorySuspect\\")}\r\n`);
r = run("suspect newest /y /nopause");
check("Suspect's renamed folder: the saves go back there", r.code === 0 && read(join(suspectSaves, "0009", "0")) === "day 20" && !existsSync(join(work, "VIctorySuspect")), r.out);

console.log(`\n${passes} passed, ${failures} failed`);
process.exit(failures ? 1 : 0);
