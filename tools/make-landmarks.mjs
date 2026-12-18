// Writes vicex\locations.txt, the places of Teleport > Landmarks and Places, from gtadb.org's landmarks:
//
//   node tools/make-landmarks.mjs <landmarks.json> <locations.txt>
//
// landmarks.json is map/data/6/landmarks.json of https://github.com/rolux/gtadb.org ("GTA VI Landmarks Data",
// CC BY 4.0). The result goes in the release zip, never in this repository.
// Each entry there: [name with its address, [x, y], size, real place, its position, size, tags, ...].
import { readFileSync, writeFileSync } from "node:fs";

const [source, target] = process.argv.slice(2);
if (!source || !target) throw new Error("node tools/make-landmarks.mjs <landmarks.json> <locations.txt>");

// Not sure to be there, or not any more.
const LEFT_OUT = /unconfirmed|uncomfirmed|demolished|closed|construction|exist|not-on-the-map|not_here|duplicate|ambiguous|fixme/;
// The menu's kinds, the first that fits: by tag, then by a word of the name.
const KINDS = [
  ["Gas Stations", /^#?gas$/, /\bGas Station\b/i],
  ["Emergency & Government", /^#?(government|hospital|police|jail|airbase)$/,
    /\b(Police|Sheriff|Fire (Station|Department|Rescue)|Hospital|Medical Center|Prison|Courthouse|City Hall|Post Office|Coast Guard)\b/i],
  ["Transport", /^#?(airport|train|metro|metromover|ferry|marina|blimp)$/,
    /\b(Airport|Airfield|Airstrip|Heliport|Helipad|Marina|Ferry|Train Station|Metro(mover)? Station|Bus (Station|Terminal)|Cruise Terminal)\b/i],
  ["Entertainment & Leisure", /^#?(leisure|sports|golf|tennis|racetrack|nightclub|stripclub)$/,
    /\b(Park|Museum|Zoo|Theat(er|re)|Cinema|Stadium|Arena|Casino|Golf|Raceway|Speedway|Oceanarium|Aquarium|Amphitheater|Nightclub)\b/i],
  ["Nature & Landmarks", /^#?(natural|landmark|sculpture|curiosity|point-of-interest)$/,
    /\b(Lighthouse|Monument|Memorial|Statue|Beach|Lake|Springs?|Hill|Mount(ain)?|Swamp|River|Falls|Island|Sound)\b/i],
];
// Shops, food, hotels and homes are what their tag says, whatever word their name has.
const SHOP = /^#?(retail|clothes|shoes|casual|formal|food|fastfood|streetfood|restaurant|bar|souvenirs|electronics|convenience|supermarket|hotel|residential|jewels|hair)$/;
const SHOP_NAME = /\b(Stores?|Shop|Apparel|Car Park|Parking|Apartments|Condominiums|Hotel|Motel)\b|['’]s$/i;
const TOWNS = new Set(["Ambrosia", "Belpoint", "Belville", "Bluegrass", "Bonanza", "Buckskin", "Capri", "Emerald Springs",
  "Gellhorn International Raceway", "Grayson", "Hamlet", "Millport", "Moreau", "Port Gellhorn", "Southwind",
  "Vinewood Beach", "Waning Sands", "Watson Bay"]);
const CITY = new Set(["Vice City", "Vice City International Airport", "Port Vice City"]);
const STREET = /\d|\b(St|Ave|Rd|Dr|Blvd|Hwy|Ln|Ct|Way|Pl|Ter|Trl|Pkwy|Bridge|Tunnel|Building|Route)\b/;

const regionOf = (place) =>
  CITY.has(place) ? "Vice City"
    : place === "Vice Beach" ? "Vice Beach"
      : TOWNS.has(place) ? "Towns"
        : /\b(Keys?|Islands?)$/.test(place) || place === "Key Lento" ? "Keys & Islands"
          : "Counties & Wilderness";

const rows = [];
const seen = new Set();
for (const [id, entry] of Object.entries(JSON.parse(readFileSync(source, "utf8")))) {
  const [address, position, , , , , tags] = entry;
  const parts = address.split(", ").map((part) => part.replace(/[|\r\n]/g, " ").trim());
  const name = parts[0].replace(/^"(.*)"$/, "$1");
  const place = parts.length > 1 ? parts.at(-1) : "";
  if (position.length !== 2 || !position.every(Number.isFinite) || !name || name.length > 48 || /[?]|^\W*$/.test(name)) continue;
  if (!place || place === "?" || tags.some((tag) => LEFT_OUT.test(tag))) continue;
  const kind = KINDS.find(([, tag]) => tags.some((t) => tag.test(t))) ?? (SHOP_NAME.test(name) || tags.some((t) => SHOP.test(t)) ? undefined : KINDS.find(([, , word]) => word.test(name)));
  if (!kind) continue;
  const region = regionOf(place);
  const quarter = parts.length > 2 ? parts.at(-2) : "";
  const district = region.startsWith("Vice") && place.length <= 10 && quarter && quarter !== "?" && !STREET.test(quarter) ? quarter : place;
  const key = `${name}|${district}`.toLowerCase();
  if (seen.has(key)) continue;
  seen.add(key);
  rows.push({ name, line: [id, position[0].toFixed(1), position[1].toFixed(1), "0", region, district, kind[0],
    tags.includes("enterable") ? "enterable" : "", name, place].join("|") });
}
rows.sort((a, b) => (a.name.toLowerCase() < b.name.toLowerCase() ? -1 : a.name.toLowerCase() > b.name.toLowerCase() ? 1 : 0));
writeFileSync(target, `# ViceX: Teleport > Landmarks and Places read this file.
# id | x | y | z (0: set down on the ground there) | region | district | category | flags | name | area
# Positions: "GTA VI Landmarks Data" (CC BY 4.0, https://creativecommons.org/licenses/by/4.0/)
#   by gtadb.org and contributors, https://map.gtadb.org
#   Changes: ViceX keeps the landmarks, transport, leisure, public services and gas stations not marked
#   unconfirmed, closed or unfinished, gives each a region and a category, and sorts them by name.
#   They are placed by the community and approximate.
# Add your own: any line in this format. Lines starting with # are ignored.
${rows.map((row) => row.line).join("\n")}
`);
console.log(`${rows.length} places`);
