"""Packs a picture of every vehicle into one file for vicex\\ (src/gta6/PicturePack.h reads it).

    python tools/dev/vehicle-pictures.py <folder of .webp> <vehicles.txt> <out: vehicle-pictures.bin> [--sheet <out.png>] [--keep <packed.bin>]

The pictures are rage.tools' (github.com/ragetools/rage.tools, img/gta6/vehicles, MIT licence), one a
vehicle, named by its model, on a clear background. Each is cropped, put in the middle of a dark
studio-like 16:9 background the size ViceX's own pictures have, and kept as a JPEG. Needs Pillow.
--keep takes the pictures the folder doesn't have from a file packed before, as they are.
Run it only when the list of vehicles or the pictures change; the packed file goes in release-data.

The file, little endian: "VXPICS01", how many (u32), 0 (u32), then for each, sorted by key:
the model's key (u64, as in vehicles.txt), where its JPEG starts (u32) and its size (u32).
"""
import io
import struct
import sys
from pathlib import Path

from PIL import Image, ImageFilter

SIZE = (480, 270)
ROOM = (432, 236)        # the vehicle fits in this
MOST_GROWTH = 1.3        # never blown up more than this
QUALITY = 86


def background():
    """Dark, a little lighter in the middle, like the menu's own panel."""
    small = Image.new("RGB", (96, 54))
    pixels = small.load()
    for y in range(54):
        for x in range(96):
            far = min(1.0, (((x - 47.5) / 60) ** 2 + ((y - 24) / 40) ** 2) ** 0.5)
            pixels[x, y] = tuple(round(a + (b - a) * far) for a, b in zip((52, 57, 72), (17, 18, 26)))
    return small.resize(SIZE, Image.BICUBIC).filter(ImageFilter.GaussianBlur(3))


def picture(source, back):
    car = Image.open(source).convert("RGBA")
    solid = car.getchannel("A").point(lambda a: 255 if a > 24 else 0).getbbox()
    if solid is None:
        raise ValueError(f"{source.name} is empty")
    car = car.crop(solid)
    grow = min(ROOM[0] / car.width, ROOM[1] / car.height, MOST_GROWTH)
    car = car.convert("RGBa").resize((round(car.width * grow), round(car.height * grow)), Image.LANCZOS).convert("RGBA")
    whole = back.convert("RGBA")
    whole.alpha_composite(car, ((SIZE[0] - car.width) // 2, (SIZE[1] - car.height) // 2))
    return whole.convert("RGB")


def unpack(path):
    """The JPEGs of a file packed before, by key."""
    data = path.read_bytes()
    if data[:8] != b"VXPICS01":
        raise ValueError(f"{path} isn't a packed file")
    count = struct.unpack_from("<I", data, 8)[0]
    entries = (struct.unpack_from("<QII", data, 16 + 16 * i) for i in range(count))
    return {key: data[at:at + size] for key, at, size in entries}


def main():
    args = sys.argv[1:]
    sheet, kept = None, {}
    if "--keep" in args:
        at = args.index("--keep")
        kept = unpack(Path(args[at + 1]))
        del args[at:at + 2]
    if "--sheet" in args:
        at = args.index("--sheet")
        sheet = args[at + 1]
        del args[at:at + 2]
    folder, vehicles, out = Path(args[0]), Path(args[1]), Path(args[2])
    back, packed, shown, missing = background(), [], [], []
    for line in vehicles.read_text("utf-8").splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        key, name = line.split()[:2]
        source = folder / f"{name.lower()}.webp"
        if not source.exists():
            if int(key, 16) in kept:
                packed.append((int(key, 16), kept[int(key, 16)]))
                shown.append(Image.open(io.BytesIO(kept[int(key, 16)])))
            else:
                missing.append(name)
            continue
        image, data = picture(source, back), io.BytesIO()
        image.save(data, "JPEG", quality=QUALITY, optimize=True)
        packed.append((int(key, 16), data.getvalue()))
        shown.append(image)
    packed.sort()
    if len({key for key, _ in packed}) != len(packed):
        raise ValueError("two vehicles with one key")
    at, index, body = 16 + 16 * len(packed), b"", b""
    for key, data in packed:
        index += struct.pack("<QII", key, at + len(body), len(data))
        body += data
    out.write_bytes(b"VXPICS01" + struct.pack("<II", len(packed), 0) + index + body)
    print(f"{out}: {len(packed)} pictures, {out.stat().st_size // 1024} KB; without one: {', '.join(missing) or 'none'}")
    if sheet:
        across, step = 10, (192, 108)
        whole = Image.new("RGB", (across * step[0], (len(shown) + across - 1) // across * step[1]))
        for i, image in enumerate(shown):
            whole.paste(image.resize(step, Image.LANCZOS), (i % across * step[0], i // across * step[1]))
        whole.save(sheet)


main()
