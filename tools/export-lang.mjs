// Writes the menu's built-in translations (src/core/lang/rows-*.inc) as the
// files ViceX reads from vicex\lang: fr.txt, es.txt, ru.txt, zh.txt, de.txt,
// and template.txt (every English text, for a new language).
//   node tools/export-lang.mjs <folder>
import { mkdirSync, readFileSync, readdirSync, writeFileSync } from "node:fs";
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
console.log(`${lines.filter((l) => l.texts).length} texts, written to ${out}`);
