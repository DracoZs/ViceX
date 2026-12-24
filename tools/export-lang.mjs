// Writes the menu's built-in translations (src/core/lang/rows-*.inc) as the
// files ViceX reads from vicex\lang: fr.txt, es.txt, ru.txt, zh.txt, de.txt,
// and template.txt (every English text, for a new language). The languages
// that are only files (lang/*.txt: pt, it, pl, tr, ja, ko) go along, checked
// against the menu's texts as they are now: a text the menu no longer has, or
// a translation with other holes, stops it; one still missing is left blank
// (it stays in English) and counted.
//   node tools/export-lang.mjs <folder>
import { existsSync, mkdirSync, readFileSync, readdirSync, writeFileSync } from "node:fs";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";

const root = resolve(dirname(fileURLToPath(import.meta.url)), "..");
const out = resolve(process.argv[2] ?? join(root, "release", "lang"));
const rowsDir = join(root, "src", "core", "lang");
const languages = [
  { code: "fr", name: "Français" },
  { code: "es", name: "Español" },
  { code: "ru", name: "Русский" },
  { code: "zh", name: "中文" },
  { code: "de", name: "Deutsch" },
];

// Each line of a rows file: a section comment, or a row of six C strings.
const literal = /"((?:[^"\\]|\\.)*)"/g;
const unescape = (text) => text.replace(/\\(.)/g, (_, c) => (c === "n" ? "\n" : c === "t" ? "\t" : c));
const lines = [];
for (const file of readdirSync(rowsDir).filter((f) => /^rows-.*\.inc$/.test(f)).sort()) {
  for (const line of readFileSync(join(rowsDir, file), "utf8").split(/\r?\n/)) {
    const section = /^\/\/ ----\s*(.+)$/.exec(line.trim());
    if (section) {
      lines.push({ section: section[1] });
      continue;
    }
    if (!line.trim().startsWith("{\"")) continue;
    const texts = [...line.matchAll(literal)].map((m) => unescape(m[1]));
    if (texts.length !== 6) throw new Error(`${file}: a row without six texts: ${line}`);
    if (texts.some((t) => t.includes("\n"))) throw new Error(`${file}: a text with a line break: ${texts[0]}`);
    lines.push({ texts });
  }
}

const header = (title) => `# ViceX menu translation: ${title}
# Each line: the English text, " = ", then the translation. Keep every {}:
# it stands for a part filled in by the menu (a name, a number...). A line
# with nothing after " = " stays in English. Lines starting with # are notes.
# Save as UTF-8. ViceX reads this file from mods\\vicex\\lang when it starts.
`;

mkdirSync(out, { recursive: true });
const write = (name, title, language, pick) => {
  const body = [header(title), language ? `language: ${language}\n` : ""];
  for (const entry of lines) {
    if (entry.section) body.push(`\n# ---- ${entry.section}\n`);
    else body.push(`${entry.texts[0]} = ${pick(entry.texts)}\n`);
  }
  writeFileSync(join(out, name), body.join("").replace(/ \n/g, "\n"), "utf8");
};
languages.forEach((lang, i) => write(`${lang.code}.txt`, lang.name, lang.name, (t) => t[i + 1]));
write("template.txt", "template for a new language (copy it as <code>.txt, like it.txt)", "Your language's name", () => "");

const english = new Set(lines.filter((l) => l.texts).map((l) => l.texts[0]));
const holes = (text) => (text.match(/\{\}|%[-+0-9.]*[a-zA-Z%]/g) ?? []).sort().join(" ");
const filesDir = join(root, "lang");
for (const file of existsSync(filesDir) ? readdirSync(filesDir).filter((f) => f.endsWith(".txt")).sort() : []) {
  const translated = new Map();
  let language = "";
  for (const line of readFileSync(join(filesDir, file), "utf8").replace(/^\uFEFF/, "").split(/\r?\n/)) {
    if (line.startsWith("language:")) language = line.slice("language:".length).trim();
    else if (line.trim() && !line.startsWith("#")) {
      // A text can hold " = " only if the menu has it that way: the longest match wins.
      let cut = -1;
      for (let at = line.indexOf(" ="); at >= 0; at = line.indexOf(" =", at + 1)) {
        if (english.has(line.slice(0, at))) cut = at;
      }
      if (cut < 0) throw new Error(`lang/${file}: the menu has no such text: ${line}`);
      const from = line.slice(0, cut);
      const to = line.slice(cut + 2).trim();
      if (translated.has(from)) throw new Error(`lang/${file}: twice: ${from}`);
      if (to && holes(from) !== holes(to)) throw new Error(`lang/${file}: other holes: ${line}`);
      translated.set(from, to);
    }
  }
  if (!language) throw new Error(`lang/${file}: no "language:" line`);
  write(file, language, language, (t) => translated.get(t[0]) ?? "");
  const missing = [...english].filter((t) => !translated.get(t)).length;
  console.log(`${file}: ${language}, ${missing ? `${missing} texts still in English` : "whole"}`);
}
console.log(`${lines.filter((l) => l.texts).length} texts, written to ${out}`);
