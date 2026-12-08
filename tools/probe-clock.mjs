// Reads a clock test recording (vicex\probe\clock-*.bin, from src/gta6/Probe.cpp)
// and lists where the game's clock could be: whole numbers that count minutes,
// the hour and seconds next to them, and values that rise at a clock's pace.
//
//   node tools/probe-clock.mjs <recording.bin | folder>   (a folder: its newest recording)
//
// The recording's layout, little-endian:
//   "VXPROBE1", u32 version (1), u64 image base, u32 image size,
//   u32 sample ms, u32 select gap ms,
//   u32 sections, each: char[8] name, u32 rva, u32 size
//   u32 candidates, each: u32 rva, u8 kind (1 small, 2 float, 3 whole number, 4 double)
//   u32 ranges, each: u32 rva, u32 bytes
//   the ranges' words at the start (u32 each, ranges in order)
//   looks, each: u32 ms since the start, u32 changes, each: u32 rva, u32 value
//   u32 0xFFFFFFFF, u32 looks
import { readdirSync, readFileSync, statSync } from "node:fs";
import { join } from "node:path";

const KINDS = { 1: "small", 2: "float", 3: "whole", 4: "double" };

function pickFile(arg) {
  if (!arg) throw new Error("usage: node tools/probe-clock.mjs <recording.bin | folder>");
  if (!statSync(arg).isDirectory()) return arg;
  const files = readdirSync(arg)
    .filter((name) => /^clock-.*\.bin$/.test(name))
    .map((name) => join(arg, name))
    .sort((a, b) => statSync(b).mtimeMs - statSync(a).mtimeMs);
  if (files.length === 0) throw new Error(`No clock-*.bin in ${arg}`);
  return files[0];
}

function parse(buffer) {
  let at = 0;
  const u8 = () => buffer.readUInt8(at++);
  const u32 = () => {
    const value = buffer.readUInt32LE(at);
    at += 4;
    return value;
  };
  const u64 = () => {
    const value = buffer.readBigUInt64LE(at);
    at += 8;
    return value;
  };
  if (buffer.toString("latin1", 0, 8) !== "VXPROBE1") throw new Error("Not a ViceX probe recording");
  at = 8;
  const version = u32();
  if (version !== 1) throw new Error(`Recording layout ${version} isn't known`);
  const base = u64();
  const imageSize = u32();
  const sampleMs = u32();
  const selectGapMs = u32();
  const sections = [];
  for (let n = u32(); n > 0; n--) {
    const name = buffer.toString("latin1", at, at + 8).replace(/\0.*$/, "");
    at += 8;
    sections.push({ name, rva: u32(), size: u32() });
  }
  const kindOf = new Map();
  for (let n = u32(); n > 0; n--) {
    const rva = u32();
    const kind = u8();
    kindOf.set(rva, [...(kindOf.get(rva) ?? []), KINDS[kind] ?? String(kind)]);
  }
  const ranges = [];
  for (let n = u32(); n > 0; n--) ranges.push({ rva: u32(), bytes: u32() });
  const start = new Map();
  for (const range of ranges) {
    for (let k = 0; k < range.bytes; k += 4) start.set(range.rva + k, u32());
  }
  const looks = [];
  while (at + 8 <= buffer.length) {
    const ms = u32();
    if (ms === 0xffffffff) break;
    const count = u32();
    const changes = new Uint32Array(count * 2);
    for (let i = 0; i < count * 2; i++) changes[i] = u32();
    looks.push({ ms, changes });
  }
  return { base, imageSize, sampleMs, selectGapMs, sections, kindOf, ranges, start, looks };
}

const hex = (value) => `0x${value.toString(16)}`;
const median = (values) => {
  if (values.length === 0) return NaN;
  const sorted = [...values].sort((a, b) => a - b);
  return sorted[Math.floor(sorted.length / 2)];
};
const stepsByOne = (from, to, wrap) => (from < wrap && to === from + 1) || (from === wrap && to === 0);
const asFloat = (word) => {
  const view = new DataView(new ArrayBuffer(4));
  view.setUint32(0, word, true);
  return view.getFloat32(0, true);
};

// Every word's changes: [{ ms, from, to }], plus its value at the end.
function history(recording) {
  const now = new Map(recording.start);
  const changes = new Map();
  for (const look of recording.looks) {
    for (let i = 0; i < look.changes.length; i += 2) {
      const rva = look.changes[i];
      const to = look.changes[i + 1];
      const from = now.get(rva) ?? 0;
      now.set(rva, to);
      if (!changes.has(rva)) changes.set(rva, []);
      changes.get(rva).push({ ms: look.ms, from, to });
    }
  }
  return { now, changes };
}

// A straight line through (seconds, value): its slope, and how well it fits (R²).
function line(points) {
  const n = points.length;
  if (n < 3) return null;
  let sx = 0, sy = 0, sxx = 0, sxy = 0, syy = 0;
  for (const [x, y] of points) {
    sx += x;
    sy += y;
    sxx += x * x;
    sxy += x * y;
    syy += y * y;
  }
  const vx = sxx - (sx * sx) / n;
  const vy = syy - (sy * sy) / n;
  if (vx <= 0 || vy <= 0) return null;
  const slope = (sxy - (sx * sy) / n) / vx;
  const r2 = ((sxy - (sx * sy) / n) ** 2) / (vx * vy);
  return { slope, r2 };
}

const file = pickFile(process.argv[2]);
const recording = parse(readFileSync(file));
const { now, changes } = history(recording);
const lastMs = recording.looks.at(-1)?.ms ?? 0;
console.log(`${file}`);
console.log(
  `image ${hex(recording.base)} (${recording.imageSize >> 20} MB), ${recording.looks.length} looks over ` +
    `${(lastMs / 1000).toFixed(0)} s, ${recording.start.size} words recorded, ${changes.size} of them changed`,
);
console.log(`sections: ${recording.sections.map((s) => `${s.name} ${hex(s.rva)}+${s.size}`).join(", ")}`);

// 1. Minutes: small numbers that only ever went up by one.
const minutes = [];
for (const [rva, list] of changes) {
  if (!(recording.kindOf.get(rva) ?? []).includes("small")) continue;
  if (list.length < 5 || !list.every((c) => stepsByOne(c.from, c.to, 59))) continue;
  // The pace from the first step to the last: steadier than any one gap,
  // which the time between looks rounds.
  const gap = (list.at(-1).ms - list[0].ms) / (list.length - 1) / 1000;
  minutes.push({ rva, list, gap, wraps: list.filter((c) => c.to === 0).map((c) => c.ms) });
}
// Seconds go up all the time by about the same step (wrapping at 60); noise doesn't.
const countsUp = (list) => {
  if (list.length < 10) return false;
  const steps = list.map((c) => (c.to - c.from + 60) % 60);
  const step = median(steps);
  return step >= 1 && step <= 30 && steps.filter((s) => Math.abs(s - step) <= Math.max(2, step / 2)).length >= list.length * 0.8;
};
minutes.sort((a, b) => b.list.length - a.list.length || a.rva - b.rva);
console.log(`\nMinutes? ${minutes.length} small numbers only ever went up by one:`);
for (const minute of minutes.slice(0, 15)) {
  const around = [];
  for (let offset = -16; offset <= 16; offset += 4) {
    if (offset === 0) continue;
    const rva = minute.rva + offset;
    if (!now.has(rva)) continue;
    const list = changes.get(rva) ?? [];
    const value = now.get(rva);
    let note = "";
    // The hour turns when the minutes do (or, in a short recording, sits
    // still at 0-23); the seconds count up all the time.
    const turnsWith = list.length > 0 && list.every((c) => minute.wraps.some((w) => Math.abs(w - c.ms) <= recording.sampleMs));
    if (turnsWith) note = list.every((c) => stepsByOne(c.from, c.to, 23)) ? " HOUR?" : " turns with it";
    else if (list.length === 0 && value <= 23 && minute.wraps.length === 0) note = " (hour?)";
    else if (value <= 59 && countsUp(list)) note = " SECONDS?";
    around.push(`${offset > 0 ? "+" : ""}${offset}: ${value}${note}`);
  }
  console.log(
    `  ${hex(minute.rva)}  up ${minute.list.length} times, every ${minute.gap.toFixed(2)} s, now ${now.get(minute.rva)}` +
      (minute.wraps.length ? `, turned ${minute.wraps.length}x` : "") +
      (around.length ? `\n      around it: ${around.join(", ")}` : ""),
  );
}

// 2. Values that rise in a straight line, and what pace they'd be for a clock.
const pace = minutes.length > 0 ? 1 / minutes[0].gap : null;  // game minutes per real second
const clockPaces = pace
  ? [
      ["minutes of the day", pace],
      ["seconds of the day", pace * 60],
      ["ms of the day", pace * 60000],
      ["hours of the day", pace / 60],
      ["fraction of the day", pace / 1440],
    ]
  : [];
const rising = [];
for (const [rva, kinds] of recording.kindOf) {
  for (const kind of kinds) {
    if (kind !== "float" && kind !== "whole") continue;
    const list = changes.get(rva) ?? [];
    if (list.length < 10) continue;
    const value = (word) => (kind === "float" ? asFloat(word) : word);
    const points = [[0, value(recording.start.get(rva))], ...list.map((c) => [c.ms / 1000, value(c.to)])];
    const fit = line(points);
    if (!fit || fit.r2 < 0.999 || fit.slope <= 0) continue;
    const match = clockPaces.find(([, p]) => Math.abs(fit.slope / p - 1) < 0.08);
    rising.push({ rva, kind, slope: fit.slope, r2: fit.r2, now: value(now.get(rva)), match: match?.[0] });
  }
}
rising.sort((a, b) => Number(Boolean(b.match)) - Number(Boolean(a.match)) || a.rva - b.rva);
console.log(`\nRising in a straight line: ${rising.length}` + (pace ? ` (a game minute every ${(1 / pace).toFixed(2)} s)` : ""));
for (const r of rising.slice(0, 25)) {
  console.log(
    `  ${hex(r.rva)}  ${r.kind}, +${r.slope.toPrecision(4)} a second, now ${typeof r.now === "number" ? r.now.toPrecision(7) : r.now}` +
      (r.match ? `  <- pace of ${r.match}` : ""),
  );
}
