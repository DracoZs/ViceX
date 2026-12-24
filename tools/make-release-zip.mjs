// Packs ViceX's release zip, the one download players get:
//   node tools/make-release-zip.mjs <mod build dir> <out.zip>
//        [--vehicles <file>] [--lang <folder>] [--data <folder>]
//        [--product <darner|larp|vodka> --version <x.y.z>]
//
// The zip holds the installer at the top and the mod under mods\, as the game builds load it:
//   install.bat, update.bat, restore-save.bat, INSTALL.txt   from installer\
//   mods/vicex/restore-save.bat           the same one, for whoever no longer has the zip
//   mods/vicex.dll                         the loader
//   mods/vicex/vicex_core.dll              the trainer
//   mods/vicex/*.png                       the menu images
//   mods/vicex/TERMS.txt                  LICENSE and THIRD-PARTY.txt, one after the other
//   mods/vicex/build.json, SHA256SUMS.txt
//   mods/vicex/vehicles.txt, lang/, body.txt, outfits.txt, locations.txt   (the optional inputs)
//
// The build dir is where CMake put the mod (build/darner/<config>). SHA256SUMS.txt lists every file of mods\
// by its path under mods\; install.bat checks the zip against it before it installs and the installed copy
// after. Player files (settings.ini, vicex.log) are never in the zip, so an install or update keeps them.
import { existsSync, mkdirSync, readdirSync, readFileSync, writeFileSync } from "node:fs";
import { dirname, join } from "node:path";
import { fileURLToPath } from "node:url";
import { sha256, zip } from "./lib/zip.mjs";

const args = process.argv.slice(2);
const option = (name) => {
  const at = args.indexOf(name);
  if (at < 0) return undefined;
  const value = args[at + 1];
  if (!value) throw new Error(`${name} needs a value`);
  args.splice(at, 2);
  return value;
};
const vehiclesFile = option("--vehicles");
const langFolder = option("--lang");
const dataFolder = option("--data");
const product = option("--product");
const version = option("--version");
if ((product === undefined) !== (version === undefined)) throw new Error("--product and --version go together");
if (product !== undefined && !/^[a-z][a-z0-9-]*$/.test(product)) throw new Error(`bad --product ${product}`);
if (version !== undefined && !/^\d+\.\d+\.\d+(-[0-9A-Za-z.-]+)?$/.test(version)) throw new Error(`bad --version ${version}`);
const [buildDir, outFile] = args;
if (!buildDir || !outFile) {
  console.error("usage: node tools/make-release-zip.mjs <darner build dir> <out.zip> [--vehicles <file>] [--lang <folder>] [--data <folder>] [--product <key> --version <x.y.z>]");
  process.exit(1);
}

/** @type {{ path: string, data: Buffer }[]} */
const files = [];
const missing = [];
const add = (from, to = from) => {
  const source = join(buildDir, from);
  if (!existsSync(source)) {
    missing.push(from);
    return;
  }
  files.push({ path: to.replace(/\\/g, "/"), data: readFileSync(source) });
};

add("vicex.dll");
add("vicex/vicex_core.dll");
const imageDir = join(buildDir, "vicex");
const images = existsSync(imageDir) ? readdirSync(imageDir).filter((file) => file.endsWith(".png")).sort() : [];
for (const required of ["menu-header.png", "menu-header-obsidian.png", "ui-mark.png"]) {
  if (!images.includes(required)) missing.push(`vicex/${required}`);
}
for (const image of images) add(`vicex/${image}`);
if (missing.length > 0) {
  console.error(`Missing in ${buildDir}: ${missing.join(", ")}`);
  process.exit(1);
}

// The optional inputs (tools/package.mjs passes them).
if (vehiclesFile) {
  if (!existsSync(vehiclesFile)) throw new Error(`No ${vehiclesFile}`);
  files.push({ path: "vicex/vehicles.txt", data: readFileSync(vehiclesFile) });
}
if (langFolder) {
  if (!existsSync(langFolder)) throw new Error(`No ${langFolder}`);
  for (const file of readdirSync(langFolder).filter((f) => f.endsWith(".txt")).sort()) {
    files.push({ path: `vicex/lang/${file}`, data: readFileSync(join(langFolder, file)) });
  }
}
const root = join(dirname(fileURLToPath(import.meta.url)), "..");
// The ready-made add-ons (addons/), checked by vicex-features --check-addons.
for (const file of readdirSync(join(root, "addons")).filter((f) => f.endsWith(".txt")).sort()) {
  files.push({ path: `vicex/addons/${file}`, data: readFileSync(join(root, "addons", file)) });
}
if (dataFolder) {
  if (!existsSync(dataFolder)) throw new Error(`No ${dataFolder}`);
  for (const file of ["body.txt", "outfits.txt", "locations.txt"]) {
    const source = join(dataFolder, file);
    if (!existsSync(source)) throw new Error(`No ${source}`);
    files.push({ path: `vicex/${file}`, data: readFileSync(source) });
  }
}

// What players agree to, and what comes from others: the repository's own two files, so they never differ.
const terms = ["LICENSE", "THIRD-PARTY.txt"]
  .map((name) => readFileSync(join(root, name), "utf8").replace(/\r\n/g, "\n").trim())
  .join(`\n\n\n${"-".repeat(76)}\n\n\n`) + "\n";
files.push({ path: "vicex/TERMS.txt", data: Buffer.from(terms.replace(/\n/g, "\r\n"), "utf8") });
files.push({ path: "vicex/restore-save.bat", data: readFileSync(join(root, "installer", "restore-save.bat")) });
if (product) files.push({ path: "vicex/build.json", data: Buffer.from(`${JSON.stringify({ product, version })}\n`, "utf8") });
const sums = files.map((file) => `${sha256(file.data)}  ${file.path.replace(/\//g, "\\")}`).join("\r\n") + "\r\n";
files.push({ path: "vicex/SHA256SUMS.txt", data: Buffer.from(sums, "utf8") });

// The installer at the top, the mod under mods/.
const installer = join(root, "installer");
const entries = ["install.bat", "update.bat", "restore-save.bat", "INSTALL.txt"].map((name) => {
  const source = join(installer, name);
  if (!existsSync(source)) throw new Error(`No ${source}`);
  return { path: name, data: readFileSync(source) };
});
for (const file of files) entries.push({ path: `mods/${file.path}`, data: file.data });

const archive = zip(entries);
mkdirSync(dirname(outFile), { recursive: true });
writeFileSync(outFile, archive);
console.log(`${outFile}  ${entries.length} files  ${(archive.length / 1024).toFixed(0)} KB`);
