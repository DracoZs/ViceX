// Puts ViceX for PengVIn together: build/pengvin/vicex, the folder that goes
// into PengVIn's mods folder, and its zip in release/.
//
//   node tools/package-pengvin.mjs --data <folder>
//
// --data: the folder with vehicles.txt, and with locations.txt in it or in
// its game folder. The library comes from pengvin/build.sh
// (build/pengvin/libvicex.so); without it the folder is still made, for
// pengvin_test, but no zip. The version is src/core/Version.h's kVersion.
import { execFileSync } from "node:child_process";
import { existsSync, mkdirSync, readdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";
import { sha256, zip } from "./lib/zip.mjs";

const root = join(dirname(fileURLToPath(import.meta.url)), "..");
const at = process.argv.indexOf("--data");
const data = at < 0 ? undefined : process.argv[at + 1];
if (!data) {
  console.error("usage: node tools/package-pengvin.mjs --data <folder with vehicles.txt and locations.txt>");
  process.exit(1);
}
const version = /kVersion = "([^"]+)"/.exec(readFileSync(join(root, "src/core/Version.h"), "utf8"))?.[1];
if (!version) throw new Error("No kVersion in src/core/Version.h");

/** @type {{ path: string, data: Buffer }[]} */
const files = [];
const add = (path, from) => files.push({ path, data: readFileSync(from) });
const text = (path, body) => files.push({ path, data: Buffer.from(body, "utf8") });

text("mod.toml", `name = "ViceX"
version = "${version}"
author = "Draco"
description = "A story-mode trainer: F4, or RB and D-pad right, opens its menu."
library = "libvicex.so"
enabled = false
abi = "1.2"
`);
add("README.md", join(root, "pengvin/README.md"));
add("icon.png", join(root, "branding/png/icon-256.png"));
const images = join(root, "branding/png");
for (const file of readdirSync(images).filter((f) => /^ui-.*\.png$/.test(f)).sort()) add(file, join(images, file));
add("menu-header.png", join(images, "menu-header@2x.png"));
add("menu-header-obsidian.png", join(images, "menu-header-obsidian@2x.png"));
add("vehicles.txt", join(resolve(data), "vehicles.txt"));
const places = ["locations.txt", "game/locations.txt"].map((f) => join(resolve(data), f)).find(existsSync);
if (!places) throw new Error(`No locations.txt in ${data}`);
add("locations.txt", places);
for (const file of readdirSync(join(root, "addons")).filter((f) => f.endsWith(".txt")).sort()) add(`addons/${file}`, join(root, "addons", file));

const work = join(root, "build/pengvin");
const lang = join(work, "lang");
rmSync(lang, { recursive: true, force: true });
execFileSync(process.execPath, [join(root, "tools/export-lang.mjs"), lang], { stdio: "inherit" });
for (const file of readdirSync(lang).filter((f) => f.endsWith(".txt")).sort()) add(`lang/${file}`, join(lang, file));

const terms = ["LICENSE", "THIRD-PARTY.txt"].map((name) => readFileSync(join(root, name), "utf8").replace(/\r\n/g, "\n").trim());
text("TERMS.txt", `${terms.join(`\n\n\n${"-".repeat(76)}\n\n\n`)}\n`);

const library = join(work, "libvicex.so");
const built = existsSync(library);
if (built) {
  const bytes = readFileSync(library);
  // An x86-64 ELF shared library, and PengVIn's entry in it.
  if (bytes.readUInt32BE(0) !== 0x7f454c46 || bytes[4] !== 2 || bytes.readUInt16LE(16) !== 3 || bytes.readUInt16LE(18) !== 62) {
    throw new Error(`${library} isn't a Linux x86-64 library`);
  }
  if (!bytes.includes("pengvin_mod_entry")) throw new Error(`${library} has no pengvin_mod_entry`);
  files.push({ path: "libvicex.so", data: bytes });
}
text("SHA256SUMS", files.map((f) => `${sha256(f.data)}  ${f.path}\n`).join(""));

const folder = join(work, "vicex");
rmSync(folder, { recursive: true, force: true });
for (const file of files) {
  mkdirSync(dirname(join(folder, file.path)), { recursive: true });
  writeFileSync(join(folder, file.path), file.data);
}
console.log(`build/pengvin/vicex  ${files.length} files`);
if (!built) {
  console.log("No build/pengvin/libvicex.so yet (pengvin/build.sh): no zip.");
} else {
  const name = `ViceX-PengVIn-${version}.zip`;
  const archive = zip(files.map((f) => ({ path: `vicex/${f.path}`, data: f.data })));
  mkdirSync(join(root, "release"), { recursive: true });
  writeFileSync(join(root, "release", name), archive);
  console.log(`release/${name}  ${(archive.length / 1024).toFixed(0)} KB  ${sha256(archive)}`);
}
