#!/usr/bin/env python3
"""Drew the first PNGs in art/: the Arduboy's pictures (from the source in
original/), pixel for pixel, coloured in.

    python3 scripts/draw_art.py [Name ...] [--force]

It never overwrites a PNG that is already in art/, unless you name it or pass
--force, so your own edits are safe. After it, run scripts/make_art.py.
(Splash_*.png are not drawn here: they are Regicide's. Font.png is Cribbage's,
with a wider M and W.)
"""
import re
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from palette import CLEAR, PAL  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
OLD = ROOT / "original" / "OilPanic" / "src" / "images"
_ = CLEAR
BLACK, WHITE, CREAM, TAN, SKIN, RED, BROWN, ORANGE, YELLOW, GREEN, SKY, BLUE, LIGHT, GREY, DARK = range(15)


# --- the Arduboy's pictures: 1 = white, 0 = black ----------------------------------------

def old(file, name, size=None):
    """The frames of an image in original/."""
    text = (OLD / f"{file}.h").read_text()
    body = re.sub(r"//[^\n]*", "", re.search(r"\b" + name + r"\[\]\s*=\s*\{(.*?)\};", text, re.S).group(1))
    v = [int(n, 0) for n in re.findall(r"0[xX][0-9a-fA-F]+|\d+", body)]
    if size:
        w, h = size
    else:
        w, h, v = v[0], v[1], v[2:]
    n = (h + 7) // 8 * w
    return [[[v[f + (y // 8) * w + x] >> (y % 8) & 1 for x in range(w)] for y in range(h)] for f in range(0, len(v), n)]


def blank(w, h, c=_):
    return [[c] * w for _i in range(h)]


def put(to, px, x, y):
    for j, row in enumerate(px):
        for i, c in enumerate(row):
            if c != _ and 0 <= y + j < len(to) and 0 <= x + i < len(to[0]):
                to[y + j][x + i] = c
    return to


def crop(px, x0, y0, x1, y1):                   # inclusive
    return [row[x0:x1 + 1] for row in px[y0:y1 + 1]]


def side_by_side(frames):
    return [sum((f[y] for f in frames), []) for y in range(len(frames[0]))]


def mirror(px, axis):                           # x becomes axis - x
    w = len(px[0])
    return [[row[axis - x] if 0 <= axis - x < w else _ for x in range(w)] for row in px]


def inside(zone, x, y):
    return zone[0] <= x <= zone[2] and zone[1] <= y <= zone[3]


def region(px, x, y, corners=False):
    """The pixels joined to (x, y) and of its colour (corners: joined at a corner will do)."""
    c = px[y][x]
    steps = [(1, 0), (-1, 0), (0, 1), (0, -1)] + ([(1, 1), (1, -1), (-1, 1), (-1, -1)] if corners else [])
    todo, seen = [(x, y)], {(x, y)}
    while todo:
        a, b = todo.pop()
        for q in ((a + i, b + j) for i, j in steps):
            if q not in seen and 0 <= q[0] < len(px[0]) and 0 <= q[1] < len(px) and px[q[1]][q[0]] == c:
                seen.add(q)
                todo.append(q)
    return seen


# --- the people -----------------------------------------------------------------------------
# They were black, with a white edge. Now the edge is black, and the black is coloured:
# body = [(x0, y0, x1, y1, colour) ...], the later over the earlier; marks = the same,
# for what was white and is not to be black.

def person(img, mask, default, body, marks):
    out = blank(len(img[0]), len(img))
    for y, row in enumerate(img):
        for x, v in enumerate(row):
            if mask[y][x]:
                c = BLACK if v else default
                for z in (marks if v else body):
                    if inside(z, x, y):
                        c = z[4]
                out[y][x] = c
    return out


def masks(file, name, img):
    return old(file, name, (len(img[0][0]), len(img[0])))


def player():
    img = old("Players", "Player")
    mask = masks("Players", "Player_Mask", img)
    top = [(14, 4, 27, 8, RED), (12, 9, 20, 18, SKIN), (21, 9, 27, 18, BROWN), (0, 7, 12, 19, BLACK),
           (6, 20, 8, 21, SKIN), (9, 20, 13, 21, RED), (13, 18, 19, 20, RED)]
    marks = [(0, 7, 13, 11, _), (0, 12, 5, 20, _), (3, 7, 10, 18, LIGHT), (3, 8, 4, 18, WHITE), (10, 8, 10, 18, GREY),
             (17, 9, 18, 10, WHITE), (20, 9, 21, 11, TAN), (14, 14, 20, 17, WHITE)]
    for f in (0, 1):                            # (a hole in the Arduboy's mask: his mouth)
        for y in range(14, 17):
            for x in range(14, 18):
                if not mask[f][y][x]:
                    mask[f][y][x], img[f][y][x] = 1, 0
    top.append((15, 15, 15, 16, BLACK))
    a = person(img[0], mask[0], BLUE, top + [(5, 27, 12, 31, BROWN), (21, 23, 25, 28, BROWN)], marks)
    b = person(img[1], mask[1], BLUE, top + [(5, 24, 9, 29, BROWN), (18, 28, 25, 31, BROWN)], marks)
    c = person(img[2], mask[2], BLUE, [(0, 9, 11, 17, RED), (0, 18, 6, 31, SKIN), (23, 17, 27, 24, BROWN), (10, 28, 19, 31, BROWN)], [])
    return side_by_side([a, b, c, mirror(c, 27)])


def small(img, mask, cap, clothes, dx, bucket, feet, throwing=False):
    """Seen from outside, with his bucket on the left. dx: how far his head is from frame 0's."""
    body = [(10, 7, 27, 11, cap), (13 + dx, 0, 24 + dx, 1, cap), (19 + dx, 0, 24 + dx, 3, cap), (12 + dx, 2, 18 + dx, 7, SKIN),
            (19 + dx, 4, 24 + dx, 7, BROWN), (*bucket, GREY)] + [(*f, BROWN) for f in feet]
    marks = [(17 + dx, 2, 20 + dx, 3, WHITE), (16 + dx, 5, 19 + dx, 6, WHITE)]
    x0, y0, x1, y1 = bucket
    marks.append((x0 + 2, y0 + (7 if throwing else 2), x1 - (4 if throwing else 2), y1 - (1 if throwing else 3), LIGHT))
    return person(img, mask, clothes, body, marks)


def player_outside():
    img = old("Players", "Player_Outside")
    mask = masks("Players", "Player_Outside_Mask", img)
    a = small(img[0], mask[0], RED, BLUE, 0, (0, 0, 11, 14), [(19, 16, 27, 18), (12, 12, 16, 15)])
    b = small(img[1], mask[1], RED, BLUE, -2, (0, 4, 9, 15), [(22, 10, 27, 15), (10, 16, 18, 18)], True)
    return side_by_side([a, b, mirror(a, 27), mirror(b, 25)])


def catcher():
    img = old("Catcher", "Catcher")
    mask = masks("Catcher", "Catcher_Mask", img)
    a = small(img[0], mask[0], YELLOW, GREEN, 0, (0, 0, 11, 14), [(19, 16, 27, 18), (12, 12, 16, 15)])
    b = small(img[1], mask[1], YELLOW, GREEN, 0, (0, 0, 11, 14), [(22, 10, 27, 15), (12, 16, 20, 18)])
    c = small(img[2], mask[2], YELLOW, GREEN, 0, (4, 0, 15, 14), [(22, 10, 27, 15), (12, 16, 20, 18)])
    d = person(img[3], mask[3], GREEN, [(8, 2, 17, 14, GREY), (18, 1, 20, 3, YELLOW), (18, 4, 21, 8, BROWN), (20, 9, 25, 15, BROWN), (8, 16, 16, 18, BROWN)],
               [(10, 3, 15, 12, LIGHT)])
    return side_by_side([a, b, c, d, mirror(c, 27), mirror(b, 27), mirror(a, 27)])


def bystanders():
    img = old("Other", "Bystanders")
    mask = masks("Other", "Bystanders_Mask", img)
    out = []
    for f in (0, 1):
        body = [(4, 0, 13, 2, BROWN), (0, 3, 19, 4, BROWN), (4, 6, 14, 10, SKIN), (0, 17, 5, 19, SKIN), (12, 17, 19, 19, SKIN)]
        if f == 1:
            body[-2:] = [(0, 12, 4, 14, SKIN), (13, 12, 19, 14, SKIN)]
        out.append(person(img[f], mask[f], DARK, body, [(8, 12, 9, 15, WHITE), (6 + (f == 0), 1, 7, 3, ORANGE)]))
    for f in (2, 3):
        body = [(4, 1, 9, 11, SKIN), (0, 12, 6, 15, SKIN), (12, 9, 19, 12, SKIN), (5, 19, 19, 23, SKIN), (5, 17, 13, 19, RED)]
        if f == 2:
            body[2] = (14, 13, 16, 19, SKIN)
        else:
            body[1:3] = [(0, 9, 5, 15, SKIN), (13, 9, 19, 16, SKIN)]
        px = person(img[f], mask[f], RED, body, [])
        for y in range(11):                     # her hair was a chequer of black and white
            for x in range(5, 19):
                hair = x >= 6 + (y > 3) * 3 and y <= x - 2 and (f == 2 or x < 18)
                if hair and mask[f][y][x] and not (x < 10 and y > 3) and y > 0:
                    px[y][x] = ORANGE if (x + y) % 2 and not img[f][y][x] else YELLOW
        out.append(px)
    return side_by_side(out)


# --- the scenes --------------------------------------------------------------------------------

def indoors():
    p = old("Scenery", "Indoors")[0]
    out = [[BLACK if v == 0 else TAN for v in row] for row in p]

    def fill(x, y, c):
        for a, b in region(p, x, y):
            out[b][a] = c

    fill(60, 45, CREAM)
    fill(60, 57, LIGHT)
    fill(5, 45, SKY)
    fill(122, 45, SKY)
    fill(45, 30, SKY)
    fill(108, 38, WHITE)
    fill(20, 62, ORANGE)
    fill(80, 62, ORANGE)
    for y in range(12):                         # the ceiling, down to the lines to its corners
        for x in range(128):
            if p[y][x] and y <= 8 + (min(x, 127 - x) - 17) * 3 // 7:
                out[y][x] = GREY
    for x in range(12, 113):                    # the pipe
        for y, c in ((3, GREEN), (4, WHITE), (5, GREEN)):
            if p[4][x] or y == 3:
                out[y][x] = c
    for x, y in [(x, y) for m in (37, 66, 94) for x in range(m - 1, m + 2) for y in range(1, 8)]:
        if p[y][x]:
            out[y][x] = YELLOW                  # its joints
    for y in range(17, 31):                     # the blind over the left door
        for x in range(15):
            if p[y][x] and p[min(y + 1, 63)][x] == 0:
                out[y][x] = WHITE
    for y in range(20, 26):                     # a gleam in the mirror
        for x in range(32, 38):
            if p[y][x]:
                out[y][x] = WHITE
    for x0, x1 in ((0, 10), (117, 127)):        # the street, through the doors
        for y in range(54, 64):
            for x in range(x0, x1 + 1):
                if out[y][x] == SKY:
                    out[y][x] = GREY
    for y in range(41, 59):                     # the cupboard by the right door
        for x in range(107, 111):
            if p[y][x] == 0 and p[y][x - 1] == 0 and y < 56 + (x > 108):
                out[y][x] = RED
    for x in range(83, 99):                     # the board on the wall: where you are, where he is
        for y in list(range(20, 25)) + list(range(26, 31)):
            if p[y][x]:
                out[y][x] = WHITE
    return out


def outdoors():
    p = [row for part in old("Scenery", "Outdoors") for row in part]
    out = [[BLACK if v == 0 else SKY for v in row] for row in p]
    white = lambda x0, y0, x1, y1, c: [out[y].__setitem__(x, c) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1) if p[y][x]]  # noqa: E731
    black = lambda x0, y0, x1, y1, c: [out[y].__setitem__(x, c) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1) if not p[y][x]]  # noqa: E731

    for cx, cy, w in ((14, 11, 17), (108, 4, 15), (6, 42, 13), (119, 38, 11)):     # clouds
        for y, (a, b) in enumerate(((5, 5), (3, 2), (1, 1), (0, 0))):
            white(max(cx + a - w // 2, 0), cy + y, min(cx + w // 2 - b, 127), cy + y, WHITE)
    white(0, 90, 127, 97, LIGHT)                # the pavement, then the road
    white(0, 98, 127, 103, GREY)
    white(42, 12, 86, 32, CREAM)                # the building's three floors
    white(38, 37, 90, 59, CREAM)
    white(30, 64, 98, 90, CREAM)
    black(43, 1, 84, 5, RED)                    # the sign
    white(43, 1, 84, 5, WHITE)
    for y0, x0, x1 in ((8, 30, 98), (33, 26, 102), (60, 18, 110)):                  # the roofs
        black(x0 + 1, y0 + 1, x1 - 1, y0 + 1, RED)
        white(x0, y0 + 2, x1, y0 + 2, RED)
    for y0, y1, left, right in ((11, 17, 40, 88), (36, 42, 36, 92), (63, 69, 28, 100)):   # under their eaves
        for y in range(y0, y1 + 1):
            for x in list(range(left - 12, left + 1)) + list(range(right, right + 12)):
                near = left - x if x <= left else x - right
                if near <= 10 - (y - y0) * 1.3 and (p[y][x] == 0 or p[y][x - 1] == 0):
                    out[y][x] = BROWN if p[y][x] else BLACK
    white(47, 16, 65, 25, WHITE)                # windows and a door
    white(47, 18, 65, 25, SKY)
    white(72, 16, 80, 32, ORANGE)
    white(72, 18, 80, 32, SKY)
    white(42, 41, 61, 59, SKY)
    white(67, 41, 86, 59, SKY)
    white(35, 68, 51, 89, SKY)
    white(55, 68, 73, 89, SKY)
    white(77, 68, 93, 89, SKY)
    for x0, y0 in ((43, 42), (68, 42), (36, 69), (56, 69), (78, 69)):               # their gleams
        for y in range(y0, y0 + 5):
            for x in range(x0, x0 + 10 - (y - y0) * 2):
                if y < 45 or y0 > 60:
                    out[y][x] = WHITE if (x + y) % 2 else SKY

    def car(x0, x1, body, sill):                # x0..x1: its sides; sill: the row its windows end above
        for y in range(76, 96):
            ink = [x for x in range(x0, x1 + 1) if not p[y][x]]
            if ink:
                white(min(ink), y, max(ink), y, body)
        white(x0 + 5, 79, x1 - 5, sill, SKY)
        for y in range(93, 95):
            ink = [x for x in range(x0 - 1, x1 + 2) if not p[y][x]]
            white(min(ink), y, max(ink), y, WHITE)

    car(25, 49, RED, 82)
    white(28, 78, 47, 78, RED)
    car(79, 103, YELLOW, 82)
    for x in (82, 99):                          # headlamps
        for y in range(87, 90):
            for i in range(3):
                out[y][x + i] = WHITE
    for x, y in region(p, 64, 88):              # the pump
        out[y][x] = ORANGE if y < 92 else GREY
    white(61, 79, 67, 83, WHITE)
    black(62, 83, 66, 83, RED)
    return out


# --- the title's man, and the lettering ---------------------------------------------------------------

def title_man(eyes=None):
    """The Arduboy title's man alone, 87 x 64, coloured in."""
    p = [list(r) for r in old("Titles", "Title")[0]]
    if eyes is not None:
        put(p, old("Titles", "Title_Eyes")[eyes], 80, 18)
    p = crop(p, 38, 0, 127, 63)                 # (coordinates below are of the Arduboy's, less 38)
    w, h = 90, 64
    for y in range(49, h):                      # the black band to his left is not him
        x = 0
        while not p[y][x]:
            p[y][x] = 1
            x += 1
    man = region(p, 57, 1, True)                # his outline, and all joined to it
    todo = [q for q in [(x, 0) for x in range(w)] + [(0, y) for y in range(h)] if q not in man]
    away = set(todo)
    while todo:                                 # everything the outline shuts out is not him
        a, b = todo.pop()
        for q in ((a + 1, b), (a - 1, b), (a, b + 1), (a, b - 1)):
            if q not in away and q not in man and 0 <= q[0] < w and 0 <= q[1] < h:
                away.add(q)
                todo.append(q)
    out = [[_ if (x, y) in away and (x, y) not in man else BLACK if not p[y][x] else SKIN for x in range(w)] for y in range(h)]

    def fill(x, y, c):
        for a, b in region(p, x, y):
            if out[b][a] != _:
                out[b][a] = c

    fill(42, 14, RED)                           # his cap
    fill(63, 6, RED)
    for y in range(3, 12):
        for x in range(51, 60):
            if out[y][x] != BLACK or (x + y) % 2:
                out[y][x] = WHITE if out[y][x] != RED else out[y][x]
    fill(16, 50, BLUE)                          # sleeves and collar
    fill(85, 45, BLUE)
    fill(73, 60, BLUE)
    fill(88, 62, BLUE)
    fill(56, 50, WHITE)                         # teeth and tongue
    fill(47, 50, WHITE)
    fill(60, 60, RED)
    for y in range(23, 32):                     # his left eye
        for x in range(43, 48):
            if p[y][x] and len(region(p, x, y)) < 150:
                fill(x, y, WHITE)
    # The right one is open to his face:
    for y in range(19, 33):
        ink = [x for x in range(56, 61) if p[y][x] == 0]
        for x in range(50 + (y < 23) * 2, max(ink, default=0)):
            if p[y][x] and not (y > 30 and x < 52):
                out[y][x] = WHITE
    return [row[3:] for row in out]


def title_eyes():
    return side_by_side([crop(title_man(f), 39, 18, 56, 41) for f in range(3)])


def lettering(px, bands, solid=8, shade=True):
    """Black letters (their thin shadow lines left out) in bands of colour, outlined, on a shadow."""
    w, h = len(px[0]), len(px)
    ink, seen = set(), set()
    for y in range(h):
        for x in range(w):
            if px[y][x] == 0 and (x, y) not in seen:
                r = region(px, x, y)
                seen |= r
                core = [q for q in r if all((q[0] + i, q[1] + j) in r for i in (0, 1) for j in (0, 1))]
                if len(core) >= solid:
                    ink |= r
    x0, y0 = min(x for x, _y in ink), min(y for _x, y in ink)
    x1, y1 = max(x for x, _y in ink), max(y for _x, y in ink)
    out = blank(x1 - x0 + 5, y1 - y0 + 5)
    edge = [(i, j) for i in range(-1, 2) for j in range(-1, 2)] + ([(2, 2), (2, 1), (1, 2), (2, 0), (0, 2)] if shade else [])
    for x, y in ink:
        for i, j in edge:
            out[y - y0 + 1 + j][x - x0 + 1 + i] = BLACK
    for x, y in ink:
        out[y - y0 + 1][x - x0 + 1] = bands[(y - y0) * len(bands) // (y1 - y0 + 1)]
    return out


HOT = [YELLOW, YELLOW, YELLOW, ORANGE, ORANGE, RED, RED]


# Letters for GAME OVER, 18 tall like READY?'s: its A, E and R, OIL's O, and G, M and V to match.
LETTERS = {
    "G": ["...#####...", ".#########.", ".#########."] + ["####...####"] * 3 + ["####......."] * 2 + ["####..#####"] * 3
         + ["####...####"] * 4 + [".#########.", ".#########.", "...#####..."],
    "A": ["..#######..", "..#######..", "..#######..", "..###.###.."] + [".####.####."] * 3 + [".###...###."] * 4
         + [".#########."] * 2 + ["###########"] + ["####...####"] * 4,
    "M": ["####.....####", "#####...#####", "#####...#####", "######.######", "######.######"] + ["#############"] * 3
         + ["####.###.####"] * 3 + ["####..#..####"] * 2 + ["####.....####"] * 5,
    "E": ["##########"] * 3 + ["####......"] * 4 + ["########.."] * 3 + ["####......"] * 5 + ["##########"] * 3,
    "O": ["...#####...", ".#########.", ".#########."] + ["####...####"] * 12 + [".#########.", ".#########.", "...#####..."],
    "V": ["####...####"] * 8 + [".####.####."] * 4 + [".#########."] + ["..#######.."] * 2 + ["...#####..."] * 2 + ["....###...."],
    "R": ["#########..", "##########.", "###########"] + ["####...####"] * 4 + ["###########", "##########.", "#########.."]
         + ["####...###."] + ["####...####"] * 7,
}


def game_over():
    lines = ["..".join(LETTERS[c][y] for c in "GAME") + "." * 7 + "..".join(LETTERS[c][y] for c in "OVER") for y in range(18)]
    return lettering([[0 if ch == "#" else 1 for ch in line] for line in lines], HOT)


def barrel():
    """A red drum: the Arduboy's black patches are its yellow label."""
    p = old("Scenery", "Barrel")[0]
    m = masks("Scenery", "Barrel_Mask", [p])[0]
    out = blank(16, 24)
    for y in range(24):
        for x in range(16):
            if m[y][x]:
                out[y][x] = BLACK if not p[y][x] else ORANGE if x < 4 else RED
                around = [(x + i, y + j) for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))]
                if not p[y][x] and all(0 <= b < 24 and 0 <= a < 16 and not p[b][a] for a, b in around):
                    out[y][x] = YELLOW
    return out


def fire():
    out = []
    img = old("Oil", "Oil_Fire")
    for p, m in zip(img, masks("Oil", "Oil_Fire_Mask", img)):
        w, h = 10, 36
        body = {(x, y) for y in range(h) for x in range(w) if m[y][x]}
        depth, left, d = {}, set(body), 0
        while left:                             # how far in from the edge: red, orange, yellow, white
            rim = {q for q in left if any((q[0] + i, q[1] + j) not in left and q[1] + j < h for i, j in ((1, 0), (-1, 0), (0, -1)))}
            rim = rim or set(left)
            for q in rim:
                depth[q] = d
            left -= rim
            d += 1
        out.append([[[RED, ORANGE, YELLOW, WHITE][min(depth[x, y], 3)] if (x, y) in body else _ for x in range(w)] for y in range(h)])
    return side_by_side(out)


def drops():
    out = []
    img = old("Oil", "Oil_Drop")
    for p, m in zip(img, masks("Oil", "Oil_Drop_Mask", img)):
        px = [[BLACK if m[y][x] and not p[y][x] else _ for x in range(7)] for y in range(8)]
        ink = [(x, y) for y in range(8) for x in range(7) if px[y][x] == BLACK]
        if len(ink) > 8:                        # a glint
            x, y = min(ink, key=lambda q: (abs(q[0] - 2) + abs(q[1] - max(i[1] for i in ink) + 2)))
            px[y][x] = WHITE
        out.append(px)
    return side_by_side(out)


def ink(file, name, colour, size=None, on=1):
    """What drawErase() drew: the 1s, in a colour."""
    return side_by_side([[[colour if v == on else _ for v in row] for row in f] for f in old(file, name, size)])


def bucket_oil():
    px = ink("Players", "Bucket", BLACK)
    for f in range(3):                          # its surface shines
        rows = [y for y in range(16) if any(px[y][f * 12 + x] == BLACK for x in range(12))]
        if rows:
            for x in range(12):
                if px[rows[0]][f * 12 + x] == BLACK:
                    px[rows[0]][f * 12 + x] = DARK
    return px


def life():
    px = ink("Scenery", "Life", RED)
    for y in range(4, 8):
        for x in range(2, 6):
            if px[y][x] == RED and y + abs(x - 3) > 5:
                px[y][x] = ORANGE
    return px


def outside_miss():
    p = old("Scenery", "outsideMiss")[0]
    m = masks("Scenery", "outsideMiss_Mask", [p])[0]
    out = blank(6, 8)
    for y in range(6):
        for x in range(4):
            if m[y][x]:
                for i in range(3):
                    for j in range(3):
                        out[y + j][x + i] = WHITE
    for y in range(6):
        for x in range(4):
            if m[y][x]:
                out[y + 1][x + 1] = BLACK
    return out


def disc(colour, text):
    """A round button, 11 x 11, with a white picture (5 x 5) in it."""
    out = blank(11, 11)
    for y in range(11):
        for x in range(11):
            r = (x - 5) ** 2 + (y - 5) ** 2
            if r <= 30:
                out[y][x] = BLACK if r > 19 else colour
    for y, row in enumerate(text.split()):
        for x, ch in enumerate(row):
            if ch == "#":
                out[y + 3][x + 3] = WHITE
    return out


def pipe():
    """The title's ceiling: the workshop's."""
    px = crop(indoors(), 0, 0, 127, 8)
    for y in range(9):
        for x in range(128):
            if px[y][x] == TAN:
                px[y][x] = GREY if y < 7 else _
            elif y >= 7 and (px[y][x] == GREY or 16 < x < 30 or 97 < x < 111):
                px[y][x] = _
    return px


def arrow():
    return [[BLACK if v == 0 else _ for v in row] for row in old("Scenery", "RightArrow")[0]]


PICTURES = {
    "Player": player,
    "Player_Outside": player_outside,
    "Catcher": catcher,
    "Bystanders": bystanders,
    "Indoors": indoors,
    "Outdoors": outdoors,
    "Bucket_Oil": bucket_oil,
    "Bucket_Tilt_LH": lambda: ink("Players", "Bucket_Tilt_LH", BLACK),
    "Bucket_Tilt_RH": lambda: ink("Players", "Bucket_Tilt_RH", BLACK),
    "Oil_Drop": drops,
    "Oil_Fire": fire,
    "Oil_Fire_Map": lambda: ink("Oil", "Oil_Fire_Map", RED),
    "Oil_Splash": lambda: ink("Oil", "Oil_Splash", BLACK),
    "Throw_LH": lambda: ink("Other", "ThrowOil_LH", BLACK),
    "Throw_RH": lambda: ink("Other", "ThrowOil_RH", BLACK),
    "Score_Digits": lambda: ink("Other", "Font", BLACK),
    "Life": life,
    "Miss": lambda: ink("Scenery", "Miss", RED),
    "Outside_Miss": outside_miss,
    "Barrel": barrel,
    "Ready": lambda: lettering(old("Scenery", "Ready")[0], HOT),
    "GameOver": game_over,
    "HighScores": lambda: lettering(old("HighScore", "HighScore_TXT")[0], HOT, 3),
    "Logo_Oil": lambda: lettering(crop(old("Titles", "Title")[0], 2, 2, 35, 23), HOT),
    "Logo_Panic": lambda: lettering(crop(old("Titles", "Title")[0], 2, 24, 63, 46), HOT),
    "Title_Man": title_man,
    "Title_Eyes": title_eyes,
    "Title_Pipe": pipe,
    "Button_A": lambda: disc(RED, ".###. #...# ##### #...# #...#"),
    "Button_B": lambda: disc(BLUE, "####. #...# ####. #...# ####."),
    "Sound_On": lambda: disc(GREEN, "..##. ..#.# ..#.. ###.. ###.."),
    "Sound_Off": lambda: disc(GREY, "#...# .#.#. ..#.. .#.#. #...#"),
    "Arrow": arrow,
}


def save(name, px):
    im = Image.new("P", (len(px[0]), len(px)))
    im.putpalette(sum((list(c) for c in PAL), []))
    im.putdata([c for row in px for c in row])
    im.save(ART / f"{name}.png")


def main():
    names = [a for a in sys.argv[1:] if not a.startswith("-")]
    unknown = [n for n in names if n not in PICTURES]
    if unknown:
        sys.exit("not drawn here: " + ", ".join(unknown))
    ART.mkdir(exist_ok=True)
    for name in names or PICTURES:
        if (ART / f"{name}.png").exists() and not names and "--force" not in sys.argv:
            print(f"kept    art/{name}.png")
            continue
        px = PICTURES[name]()
        save(name, px)
        print(f"drew    art/{name}.png  {len(px[0])} x {len(px)}")


if __name__ == "__main__":
    main()
