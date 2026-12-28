#!/usr/bin/env python3
"""Builds src/images/Sprites.h and Sprites.cpp, Oil Panic's art on CHGame.

    python3 scripts/make_art.py            (from anywhere)

Every sprite is a PNG in art/, named as the game names it (art/Indoors.png is
Images::Indoors), drawn at the size it appears on the screen. Edit them freely
and run this again.

- Colours: a PNG may be indexed in the game's palette (PAL in
  scripts/palette.py; index 15 = clear) or RGB(A). RGB(A) colours go to the
  nearest palette colour (after undoing the colour profile some Mac editors
  save with, which shifts them), and see-through pixels, or magenta
  (255, 0, 255), to clear.
- Sheets: the PNGs matched in SHEETS below are rows of frames, left to right,
  all of one width. SHEETS says how many. A sheet gives Images::Name[] (its
  frames, in order), Images::Name_Frames (how many) and Name_Width and
  Name_Height (a frame's size). Any other PNG gives Images::Name, Name_Width
  and Name_Height.
- The splash (art/Splash_*.png) is in the splash's own palette (SPLASH_PAL).

- The font is art/Font.png, laid out as FONT_ROWS below.

art/sheet.png is a preview of every sprite, 4x.

Each sprite is in CHGame's span4 format (gfx_sprite4: w, h, then each row's
runs, colour 15 = clear).
"""

import sys
from fnmatch import fnmatchcase
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from palette import CLEAR, PAL, SPLASH_PAL  # noqa: E402,F401  (PAL is imported from here by the other scripts)

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
OUT = ROOT / "src" / "images"
SHEET = "sheet.png"

SHEETS = {                      # name (* = anything): how many frames
    "Player": 4,                # running, running, leaning out of the left door, the right
    "Player_Outside": 4,        # left: carrying, throwing; right: carrying, throwing
    "Catcher": 7,               # turning, from facing left to facing right
    "Bystanders": 4,            # him: calm, hit; her: calm, hit
    "Bucket_Oil": 3,            # one drop, two, three
    "Bucket_Tilt_*": 3,
    "Oil_Drop": 3,              # forming, forming, falling
    "Oil_Fire": 4,              # growing
    "Oil_Fire_Map": 4,
    "Oil_Splash": 5,
    "Throw_*": 3,
    "Score_Digits": 10,         # 0 to 9
    "Title_Eyes": 3,
}

# art/Font.png: the letters, in these rows, each in a cell of FONT_CELL. A letter is
# as wide as its ink, so one drawn wider or narrower (up to 6) moves the text along.
# Its colour is the game's to choose: any pixel that is not clear is ink.
FONT = "Font"
FONT_CELL = (6, 8)
FONT_ROWS = ["ABCDEFGHIJKLM", "NOPQRSTUVWXYZ", "abcdefghijklm", "nopqrstuvwxyz", "0123456789!.?", "-',+:"]


def frame_count(name):
    """How many frames a PNG has, or None if it is not a sheet."""
    return next((n for pattern, n in SHEETS.items() if fnmatchcase(name, pattern)), None)


def palette_of(name):
    return SPLASH_PAL if name.startswith("Splash_") else PAL


def to_srgb(im):
    """RGBA, in sRGB: some editors save a PNG in a colour profile of their own
    (Preview's "Generic RGB"), which shifts every colour a little."""
    icc = im.info.get("icc_profile")
    rgba = im.convert("RGBA")
    if not icc:
        return rgba
    import io
    from PIL import ImageCms
    try:
        src = ImageCms.ImageCmsProfile(io.BytesIO(icc))
        rgb = ImageCms.profileToProfile(rgba.convert("RGB"), src, ImageCms.createProfile("sRGB"), outputMode="RGB")
    except Exception:
        return rgba
    rgb.putalpha(rgba.getchannel("A"))
    return rgb


def load_png(path, pal):
    im = Image.open(path)
    if im.mode == "P":
        p = im.getpalette() or []
        if len(p) >= 45 and [tuple(p[i * 3:i * 3 + 3]) for i in range(15)] == pal[:15]:
            return [[im.getpixel((x, y)) & 15 for x in range(im.width)] for y in range(im.height)]
    im = to_srgb(im)
    cache = {}

    def colour(p):
        if p not in cache:
            # The nearest of all 16, so a near-magenta (an editor's colour management
            # can turn #FF00FF into #FB00FF) is still clear.
            if p[3] < 128:
                cache[p] = CLEAR
            else:
                cache[p] = min(range(16), key=lambda i: sum((a - b) ** 2 for a, b in zip(p[:3], pal[i])))
        return cache[p]
    return [[colour(im.getpixel((x, y))) for x in range(im.width)] for y in range(im.height)]


def span4(pixels):
    """w, h, then per row: the number of runs, then each run as (length - 1) << 4 | colour."""
    h = len(pixels)
    w = len(pixels[0]) if h else 0
    out = [w, h]
    for row in pixels:
        row = list(row)
        while row and row[-1] == CLEAR:
            row.pop()
        runs = []
        i = 0
        while i < len(row):
            c = row[i]
            n = 1
            while i + n < len(row) and row[i + n] == c and n < 16:
                n += 1
            runs.append(((n - 1) << 4) | c)
            i += n
        out.append(len(runs))
        out += runs
    return out


def c_bytes(data, per_line=24):
    return "\n".join("    " + ", ".join(f"0x{b:02x}" for b in data[i:i + per_line]) + ","
                     for i in range(0, len(data), per_line))


def frames_of(name, px):
    """A sheet's frames, left to right."""
    n = frame_count(name)
    w = len(px[0])
    if w % n:
        sys.exit(f"art/{name}.png is {w} wide, which does not divide into its {n} frames (SHEETS in make_art.py)")
    fw = w // n
    return [[row[i * fw:(i + 1) * fw] for row in px] for i in range(n)]


def font_data(px):
    """For each letter from '!' to 'z': its width, then its columns (bit 0 = the top row). Width 0: none."""
    fw, fh = FONT_CELL
    if len(px) != fh * len(FONT_ROWS) or len(px[0]) != fw * max(map(len, FONT_ROWS)):
        sys.exit(f"art/{FONT}.png must stay {fw * max(map(len, FONT_ROWS))} x {fh * len(FONT_ROWS)}")
    table = {}
    for r, line in enumerate(FONT_ROWS):
        for k, ch in enumerate(line):
            cols = [sum((px[r * fh + y][k * fw + x] != CLEAR) << y for y in range(fh)) for x in range(fw)]
            while cols and not cols[-1]:
                cols.pop()
            while cols and not cols[0]:
                cols.pop(0)
            table[ch] = cols
    return [([len(c)] + c + [0] * fw)[:fw + 1] for c in (table.get(chr(i), []) for i in range(33, 123))]


def check_palettes():
    """PAL and SPLASH_PAL must be the game's own colours, Palettes:: in src/utils/Palettes.h."""
    import re
    src = (ROOT / "src" / "utils" / "Palettes.h").read_text()
    for name, pal in (("Game", PAL), ("Splash", SPLASH_PAL)):
        body = re.search(r"\b" + name + r"\[16\]\s*=\s*\{(.*?)\};", src, re.S).group(1)
        body = re.sub(r"//[^\n]*", "", body)
        game = [int(v, 16) for v in re.findall(r"0x([0-9A-Fa-f]{3})\b", body)]
        want = [((r * 15 + 127) // 255) << 8 | ((g * 15 + 127) // 255) << 4 | ((b * 15 + 127) // 255) for r, g, b in pal]
        if game != want:
            sys.exit(f"Palettes::{name} in src/utils/Palettes.h is not scripts/palette.py's colours: change them together\n"
                     f"  Palettes.h: {' '.join(f'{v:03X}' for v in game)}\n  palette.py: {' '.join(f'{v:03X}' for v in want)}")


def main():
    check_palettes()
    pngs = sorted(p for p in ART.glob("*.png") if p.name != SHEET)
    skipped = [p.name for p in pngs if not p.stem.isidentifier()]
    if skipped:
        print("skipped (not a C name): " + ", ".join(skipped))
    pngs = [p for p in pngs if p.stem.isidentifier() and p.stem != FONT]
    if not pngs:
        sys.exit("no PNGs in art/")
    missing = [s for s in SHEETS if not any(fnmatchcase(p.stem, s) for p in pngs)]
    if missing:
        sys.exit("SHEETS names PNGs that are not in art/: " + ", ".join(missing))

    # (C name, pixels, palette) for every sprite; sheets as their frames.
    sprites = []
    sheets = []
    for p in pngs:
        pal = palette_of(p.stem)
        px = load_png(p, pal)
        if frame_count(p.stem):
            frames = frames_of(p.stem, px)
            sheets.append((p.stem, len(frames), len(frames[0][0]), len(frames[0])))
            sprites += [(f"{p.stem}_{i:02d}", f, pal, False) for i, f in enumerate(frames)]
        else:
            sprites.append((p.stem, px, pal, True))

    h = ["// Generated by scripts/make_art.py from art/*.png: do not edit.", "", "#pragma once", "",
         "#include <stdint.h>", "", "namespace Images {", ""]
    cpp = ["// Generated by scripts/make_art.py from art/*.png: do not edit.", "", '#include "Sprites.h"', "",
           "namespace Images {", ""]
    total = 0
    for name, px, _, single in sprites:
        data = span4(px)
        total += len(data)
        h.append(f"    extern const uint8_t {name}[];{' ' * max(1, 28 - len(name))}// {len(px[0])} x {len(px)}")
        if single:
            h.append(f"    constexpr uint8_t {name}_Width = {len(px[0])}, {name}_Height = {len(px)};")
        cpp.append(f"const uint8_t {name}[] = {{\n{c_bytes(data)}\n}};\n")
    if sheets:
        h += ["", "    // The sheets: their frames, in order (SHEETS in scripts/make_art.py).", ""]
    for name, n, fw, fh in sheets:
        h.append(f"    constexpr uint8_t {name}_Frames = {n}, {name}_Width = {fw}, {name}_Height = {fh};")
        h.append(f"    extern const uint8_t * const {name}[{name}_Frames];")
        cpp.append(f"const uint8_t * const {name}[{name}_Frames] = {{\n    "
                   + ", ".join(f"{name}_{i:02d}" for i in range(n)) + ",\n};\n")
        total += 4 * n
    glyphs = font_data(load_png(ART / f"{FONT}.png", PAL))
    h += ["", "    // The font: '!' to 'z', each its width (0: no such letter) and its columns.", "",
          f"    extern const uint8_t Font[{len(glyphs)}][{FONT_CELL[0] + 1}];"]
    cpp.append(f"const uint8_t Font[{len(glyphs)}][{FONT_CELL[0] + 1}] = {{\n"
               + "\n".join("    { " + ", ".join(f"0x{b:02x}" for b in g) + " }," for g in glyphs) + "\n};\n")
    total += len(glyphs) * (FONT_CELL[0] + 1)
    h += ["", "}", ""]
    cpp += ["}", ""]

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "Sprites.h").write_text("\n".join(h))
    (OUT / "Sprites.cpp").write_text("\n".join(cpp))

    # A sheet of every sprite, 4x, on navy, to look at.
    x = y = rowh = 0
    W = 300
    place = []
    for name, px, pal, _ in sprites:
        w, hh = len(px[0]), len(px)
        if x + w > W:
            x, y, rowh = 0, y + rowh + 3, 0
        place.append((px, pal, x, y))
        x += w + 3
        rowh = max(rowh, hh)
    sheet = Image.new("RGB", (W, y + rowh), (40, 40, 90))
    for px, pal, ox, oy in place:
        for yy, row in enumerate(px):
            for xx, c in enumerate(row):
                if c != CLEAR:
                    sheet.putpixel((ox + xx, oy + yy), pal[c])
    sheet.resize((sheet.width * 4, sheet.height * 4), Image.NEAREST).save(ART / SHEET)
    print(f"{len(sprites)} sprites ({len(sheets)} sheets), {total} bytes. Preview: {(ART / SHEET).relative_to(ROOT)}")


if __name__ == "__main__":
    main()
