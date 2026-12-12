// Packs the darner mod the launcher carries inside ViceX.exe:
//   node tools/make-launcher-payload.mjs <darner build dir> <out.zip>
//        [--vehicles <file>] [--lang <folder>] [--data <folder>]
//        [--product <darner|larp|vodka> --version <x.y.z>]
//
// The build dir is where CMake put the mod (build/darner/<config>):
//   vicex.dll                 the loader
//   vicex/vicex_core.dll      the trainer
//   vicex/*.png               the menu images
//   vicex/TERMS.txt, vicex/SHA256SUMS.txt
//
// The optional inputs are the same ones tools/package.mjs takes for the
// manual download: the vehicle list, the menu translations and the game's
// data lists (body.txt, outfits.txt, locations.txt). The launcher unpacks the payload into
// %USERPROFILE%\vicex at run time. Player files (settings.ini, vicex.log)
// are never part of the payload.
import { existsSync, mkdirSync, readdirSync, readFileSync, writeFileSync } from "node:fs";
import { dirname, join } from "node:path";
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
  console.error("usage: node tools/make-launcher-payload.mjs <darner build dir> <out.zip> [--vehicles <file>] [--lang <folder>] [--data <folder>] [--product <key> --version <x.y.z>]");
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

// The same extra files the manual zip carries (tools/package.mjs).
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
if (dataFolder) {
  if (!existsSync(dataFolder)) throw new Error(`No ${dataFolder}`);
  for (const file of ["body.txt", "outfits.txt", "locations.txt"]) {
    const source = join(dataFolder, file);
    if (!existsSync(source)) throw new Error(`No ${source}`);
    files.push({ path: `vicex/${file}`, data: readFileSync(source) });
  }
}

const terms = `ViceX terms of use

These terms apply to ViceX, the GTA VI trainer bundled with the launcher.

1. ViceX is free. You may download it and use it on your own computers.
2. Story mode only. Don't use ViceX in any online mode.
3. Don't sell ViceX, don't charge for access to it, and don't upload it or
   changed copies of it anywhere else.
4. No warranty. ViceX is provided as it is. Back up your saves before you
   use it. As far as the law allows, the ViceX authors aren't responsible
   for lost saves, crashes or other problems.
5. ViceX is an independent fan project. It isn't made, endorsed or
   supported by Rockstar Games, Take-Two Interactive or the makers of
   darner, larp or VODKA. Grand Theft Auto and GTA are trademarks of
   Take-Two Interactive.
6. darner, larp and VODKA aren't part of ViceX. They have their own terms.

These terms are a plain-language draft. They haven't been reviewed by a
lawyer.

Third-party notice

How ViceX waits for the game's own tasks (Spawn person and Bodyguards)
follows ViceHook's spawning notes and code
(https://github.com/ACDevkit/vicehook), used under the MIT License:

  MIT License

  Copyright (c) 2026 Ethan Aldrich

  Permission is hereby granted, free of charge, to any person obtaining a
  copy of this software and associated documentation files (the
  "Software"), to deal in the Software without restriction, including
  without limitation the rights to use, copy, modify, merge, publish,
  distribute, sublicense, and/or sell copies of the Software, and to
  permit persons to whom the Software is furnished to do so, subject to
  the following conditions:

  The above copyright notice and this permission notice shall be included
  in all copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
  OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
  MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
  IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
  CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
  TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
  SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
`;
files.push({ path: "vicex/TERMS.txt", data: Buffer.from(terms.replace(/\n/g, "\r\n"), "utf8") });
if (product) files.push({ path: "vicex/build.json", data: Buffer.from(`${JSON.stringify({ product, version })}\n`, "utf8") });
const sums = files.map((file) => `${sha256(file.data)}  ${file.path.replace(/\//g, "\\")}`).join("\r\n") + "\r\n";
files.push({ path: "vicex/SHA256SUMS.txt", data: Buffer.from(sums, "utf8") });

const archive = zip(files);
mkdirSync(dirname(outFile), { recursive: true });
writeFileSync(outFile, archive);
console.log(`${outFile}  ${files.length} files  ${(archive.length / 1024).toFixed(0)} KB`);
