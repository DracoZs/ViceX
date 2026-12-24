// Packages ViceX's GTA Hub release in release/, ready to upload as it is:
//
//   release/v<version>/
//     ViceX-<version>.zip     install.bat, update.bat, restore-save.bat, INSTALL.txt and the mod under mods\ (make-release-zip.mjs)
//     SHA256SUMS.txt          the zip's checksum, which update.bat checks the download against
//
//   node tools/package.mjs [mod build dir] [--product <key>]
//        [--vehicles <file>] [--lang <folder>] [--data <folder>]
//
// The mod build dir is where CMake put the mod (build/darner/<config>; default build/darner). --product says
// which host's repository the release is for (package.json's vicex.product by default); it's written into the
// zip's mods/vicex/build.json. The version is src/core/Version.h's kVersion.
import { mkdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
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
const productOption = option("--product");
const extras = [];
for (const name of ["--vehicles", "--lang", "--data"]) {
  const value = option(name);
  if (value) extras.push(name, resolve(value));
}
const modDir = resolve(root, args[0] ?? join("build", "darner"));
const product = productOption ?? JSON.parse(readFileSync(join(root, "package.json"), "utf8")).vicex?.product;
if (!product) throw new Error("No --product and no vicex.product in package.json");

const version = /kVersion = "([^"]+)"/.exec(readFileSync(join(root, "src/core/Version.h"), "utf8"))?.[1];
if (!version) throw new Error("No kVersion in src/core/Version.h");

const tag = `v${version}`;
const dir = join(root, "release", tag);
rmSync(dir, { recursive: true, force: true });
mkdirSync(dir, { recursive: true });
const zipName = `ViceX-${version}.zip`;
execFileSync(process.execPath, [join(root, "tools/make-release-zip.mjs"), modDir, join(dir, zipName),
  ...extras, "--product", product, "--version", version], { stdio: "inherit" });
const line = `${sha256(readFileSync(join(dir, zipName)))}  ${zipName}`;
writeFileSync(join(dir, "SHA256SUMS.txt"), `${line}\n`);
console.log(`release/${tag}/${zipName}  ${(readFileSync(join(dir, zipName)).length / 1024).toFixed(0)} KB`);
console.log(`  ${line}`);
