// Packages the two GTA Hub releases in release/, one folder each, ready to
// upload as they are:
//
//   release/v<version>/                ViceX itself, for this repository's host
//     ViceX-payload-<version>.zip      the mod the launcher installs
//     SHA256SUMS.txt
//   release/launcher-v<lversion>/      the launcher, released on its own
//     ViceX-Launcher-<lversion>.exe    the portable launcher (what it updates itself to)
//     ViceX-Setup-<lversion>.exe       the one-click installer around the same launcher
//     SHA256SUMS.txt
//
//   node tools/package.mjs [mod build dir] [--launcher <exe>] [--setup <exe>] [--product <key>]
//        [--vehicles <file>] [--lang <folder>] [--data <folder>]
//
// The mod build dir is where CMake put the mod (build/darner/<config>;
// default build/darner). The launcher is the ViceX.exe CMake or
// build\build-launcher.bat built (default build/ViceX.exe); without one only
// the payload is packed. The installer is the ViceX-Setup.exe beside it
// (build\build-setup.bat, or CMake's), packed when it's there and carries the
// same launcher version. --product says which host's edition the payload is
// (package.json's vicex.product by default); it's written into the payload's
// vicex/build.json, and the launcher refuses a payload of another edition.
// The launcher downloads SHA256SUMS.txt with each asset and installs nothing
// whose checksum doesn't match.
import { copyFileSync, existsSync, mkdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { execFileSync } from "node:child_process";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";
import { sha256 } from "./lib/zip.mjs";

const root = join(dirname(fileURLToPath(import.meta.url)), "..");
const args = process.argv.slice(2);
const option = (name) => {
  const at = args.indexOf(name);
  if (at < 0) return undefined;
  const value = args[at + 1];
  if (!value) throw new Error(`${name} needs a value`);
  args.splice(at, 2);
  return value;
};
const launcherOption = option("--launcher");
const setupOption = option("--setup");
const productOption = option("--product");
const extras = [];
for (const name of ["--vehicles", "--lang", "--data"]) {
  const value = option(name);
  if (value) extras.push(name, resolve(value));
}
const modDir = resolve(root, args[0] ?? join("build", "darner"));
const launcherExe = resolve(root, launcherOption ?? join("build", "ViceX.exe"));
const setupExe = resolve(root, setupOption ?? join(dirname(launcherExe), "ViceX-Setup.exe"));
const product = productOption ?? JSON.parse(readFileSync(join(root, "package.json"), "utf8")).vicex?.product;
if (!product) throw new Error("No --product and no vicex.product in package.json");

const version = /kVersion = "([^"]+)"/.exec(readFileSync(join(root, "src/core/Version.h"), "utf8"))?.[1];
if (!version) throw new Error("No kVersion in src/core/Version.h");
const launcherHeader = readFileSync(join(root, "src/launcher/LauncherVersion.h"), "utf8");
const parts = Object.fromEntries([...launcherHeader.matchAll(/#define VICEX_LAUNCHER_VERSION_(\w+) (\d+)/g)].map((m) => [m[1], m[2]]));
const launcherVersion = `${parts.MAJOR}.${parts.MINOR}.${parts.PATCH}`;
if (!/^\d+\.\d+\.\d+$/.test(launcherVersion)) throw new Error("No launcher version in src/launcher/LauncherVersion.h");

const outDir = join(root, "release");
const fresh = (dir) => {
  rmSync(dir, { recursive: true, force: true });
  mkdirSync(dir, { recursive: true });
  return dir;
};
const writeSums = (dir, names) => {
  const lines = names.map((name) => `${sha256(readFileSync(join(dir, name)))}  ${name}`);
  writeFileSync(join(dir, "SHA256SUMS.txt"), `${lines.join("\n")}\n`);
  return lines;
};
const report = (dir, name) => console.log(`release/${dir}/${name}  ${(readFileSync(join(outDir, dir, name)).length / 1024).toFixed(0)} KB`);

// ViceX: the payload zip, packed with its edition and version.
const editionTag = `v${version}`;
const editionDir = fresh(join(outDir, editionTag));
const payloadName = `ViceX-payload-${version}.zip`;
execFileSync(process.execPath, [join(root, "tools/make-launcher-payload.mjs"), modDir, join(editionDir, payloadName),
  ...extras, "--product", product, "--version", version], { stdio: "inherit" });
report(editionTag, payloadName);
for (const line of writeSums(editionDir, [payloadName])) console.log(`  ${line}`);

// The launcher, if it was built.
if (existsSync(launcherExe)) {
  const launcherTag = `launcher-v${launcherVersion}`;
  const launcherDir = fresh(join(outDir, launcherTag));
  const exeName = `ViceX-Launcher-${launcherVersion}.exe`;
  copyFileSync(launcherExe, join(launcherDir, exeName));
  report(launcherTag, exeName);
  const names = [exeName];
  if (existsSync(setupExe)) {
    const setupName = `ViceX-Setup-${launcherVersion}.exe`;
    copyFileSync(setupExe, join(launcherDir, setupName));
    report(launcherTag, setupName);
    names.push(setupName);
  } else {
    console.warn(`No ${setupExe}: packed the launcher without its installer. Build it (CMake, or build\\build-setup.bat).`);
  }
  for (const line of writeSums(launcherDir, names)) console.log(`  ${line}`);
} else {
  console.warn(`No ${launcherExe}: packed the payload only. Build the launcher (CMake, or build\\build-launcher.bat) for its release.`);
}
