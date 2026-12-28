"""Oil Panic's colours: the one place they are defined for the scripts.

Each colour is exact in RGB444, the 12-bit colour the CHGame screen shows
(every channel a multiple of 17), so a colour picked from the swatches
(art/palette/OilPanic.clr) is the colour on the screen.

15 is "clear" in the PNGs: the sprites never draw it.

If you change GAME, change Palettes::Game in src/utils/Palettes.h to match,
then run:

    python3 scripts/make_art.py         (the sprites)
    python3 scripts/make_swatches.py    (the swatch files)
"""

# (name, (r, g, b)), by palette index.
GAME = [
    ("black",       (0x00, 0x00, 0x00)),    #  0  outlines, and oil
    ("white",       (0xFF, 0xFF, 0xFF)),    #  1
    ("cream",       (0xFF, 0xEE, 0xBB)),    #  2  walls
    ("tan",         (0xCC, 0x99, 0x55)),    #  3  walls in the shade
    ("skin",        (0xFF, 0xBB, 0x88)),    #  4
    ("red",         (0xEE, 0x22, 0x22)),    #  5  your cap
    ("brown",       (0x77, 0x33, 0x11)),    #  6
    ("orange",      (0xFF, 0x88, 0x11)),    #  7
    ("yellow",      (0xFF, 0xDD, 0x33)),    #  8
    ("green",       (0x22, 0x99, 0x44)),    #  9  your colleague
    ("sky",         (0x88, 0xCC, 0xFF)),    # 10  and glass
    ("blue",        (0x22, 0x55, 0xCC)),    # 11  your overalls
    ("light grey",  (0xCC, 0xCC, 0xDD)),    # 12
    ("grey",        (0x88, 0x88, 0x99)),    # 13
    ("dark grey",   (0x44, 0x44, 0x55)),    # 14
    ("clear",       (0xFF, 0x00, 0xFF)),    # 15
]

# The splash screen's own colours (Press Play On Tape's splash, Regicide's),
# loaded while it shows: Palettes::Splash.
SPLASH = [
    ("black",       (0, 0, 0)),
    ("white",       (255, 255, 255)),
    ("blue",        (0, 0, 255)),
    ("light blue",  (37, 155, 255)),
    ("red",         (251, 0, 61)),
    ("orange",      (253, 146, 9)),
    ("yellow",      (255, 255, 10)),
    ("dark green",  (15, 119, 64)),
] + [("", (0, 0, 0))] * 7 + [("clear", (255, 0, 255))]

PAL = [c for _, c in GAME]
SPLASH_PAL = [c for _, c in SPLASH]

CLEAR = 15
