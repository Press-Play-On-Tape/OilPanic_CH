# Oil Panic for CHGame

The pipes are leaking. Catch the drops in your bucket before they reach the floor and start a fire, then empty it out of a door to your colleague on the balcony below. Miss him and the customers get it. After the two-screen Game & Watch.

This is Press Play On Tape's Arduboy game, ported to CHGame. The Arduboy project is kept, unchanged, in [original/](original/). The splash screen is Regicide's.

## Controls

| Button | Playing | Menus |
|---|---|---|
| LEFT / RIGHT | Run to the next leak or door. At a door, the same way again throws the oil | Turn the pages of how to play; choose a letter's place |
| B | The same as RIGHT | On the title: the high scores |
| UP / DOWN | | On the title: sound on or off. Change a letter of your name |
| A | | Start, go on |
| START / SELECT | Pause (then B gives up) | Hold SELECT on the high scores to clear them |

Hold START for 3 seconds to go back to the CHGame menu. The high scores and the sound setting are saved.

## What is different from the Arduboy

- **Both screens at once.** The Arduboy showed the workshop or the street, whichever you were in. CHGame's screen is twice as tall, so the workshop is above and the street below, as on the Game & Watch. Every picture is still its original size. The street still follows falling oil down to the customers.
- **Colour.** The pictures are the Arduboy's, pixel for pixel, coloured in.
- **How to play** acts out each page across the full width, with the words below it.
- **Speed.** The game speeds up with the score as before, but the screen stays at 50 frames a second. It stops getting faster at 160 steps a second (960 points).
- **Pause** is new.

These were put right:

- After a miss on the right, the street came back 4 pixels too low, and lower again after each one.
- Going outside again while oil was still falling cancelled it, so the miss cost nothing, and could leave the street part-way down. The oil now always lands, and you can't throw again until it has.
- Points were given when you threw, whether or not it was then caught. They are now given when it is caught. If your colleague is there when you throw, he always catches it.
- Throwing an empty bucket to him no longer plays the scoring sound.
- Your colleague starts each game from the same place. Starting from some pages of how to play could leave him off the end of the balcony.

## Art

Every picture is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data and the game:

```
python3 scripts/make_art.py
sh scripts/build.sh
```

`make_art.py` writes `src/images/Sprites.h` and `Sprites.cpp`, plus `art/sheet.png` (every picture, 4×) so you can check the result. Don't edit `sheet.png`: it is not read.

| Picture | What it is |
|---|---|
| `Indoors`, `Outdoors` | The two views. The street is 104 tall: the bottom 40 rows show when oil falls |
| `Player` | You indoors: running (2), leaning out of the left door, the right |
| `Player_Outside` | You at a door: left, carrying and throwing; right, the same |
| `Catcher` | Your colleague, turning from left to right (7) |
| `Bystanders` | The customers: him, calm and hit; her, the same |
| `Bucket_Oil`, `Bucket_Tilt_LH`, `_RH` | The oil in your bucket: one drop, two, three |
| `Oil_Drop`, `Oil_Fire`, `Throw_LH`, `Throw_RH`, `Oil_Splash` | Drops forming and falling, fire growing, oil thrown, and landing |
| `Oil_Fire_Map` | The fire as seen through the door from the street |
| `Life`, `Miss`, `Outside_Miss`, `Score_Digits` | The misses in each view, and the score |
| `Title_*`, `Logo_*`, `HighScores`, `Ready`, `GameOver`, `Barrel`, `Arrow`, `Button_*`, `Sound_*` | The title, lettering and menus. `Title_Eyes` is three looks, laid over `Title_Man` |
| `Font` | The letters, in cells of 6 × 8. Any colour will do: the game picks its own |
| `Splash_*` | The splash screen, in its own colours |

- **Sheets:** pictures with several frames have them side by side, all one width. `SHEETS` in [scripts/make_art.py](scripts/make_art.py) says how many.
- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** there are 15. Any other colour becomes the nearest of them. To pick them in an editor, use [art/palette/OilPanic.clr](art/palette/) (the Mac colour picker: Colour Palettes tab, menu > Open..., or copy it to `~/Library/Colors`), or `OilPanic.ase` or `.gpl` for other paint programs. `OilPanic_Splash.*` hold the splash's colours.
- **Changing the colours themselves:** they are in two places that must agree, [scripts/palette.py](scripts/palette.py) and [src/utils/Palettes.h](src/utils/Palettes.h). `make_art.py` stops if they don't. Then run `python3 scripts/make_swatches.py`.

`scripts/draw_art.py` drew the first PNGs. It never overwrites one already in `art/` unless you name it or pass `--force`, so your edits are safe.

## Changing how it plays

Speeds, delays and lives are in [src/utils/Constants.h](src/utils/Constants.h). The sounds and the title's tune are in [src/sounds/Sounds.h](src/sounds/Sounds.h).

## Building

Open `OilPanic_CH.ino` in the Arduino IDE with the CHGame board package, then choose board Rev0 or Rev1. Or, without the IDE:

```
sh scripts/build.sh            # both boards; or rev0 / rev1
python3 scripts/make_chgame.py # packs both into build/OilPanic_CH.chgame, for the SD card menu
```

It uses about 34 KB of the 50.9 KB of flash and 12.1 KB of the 18.4 KB of RAM.

The menu picture, `docs/cart.png`, is the title screen, made by `python3 scripts/make_cart.py` after a host test run.

## Testing on a computer

```
sh scripts/host_test/run.sh
```

This plays the game on a Mac, with the CHGame library's own drawing and saving. An autopilot goes through every screen and plays 72 games, 12 of them at or near full speed, checking the score, the lives and the saved names. It stops on undefined behaviour, a failed check, or anything drawn past the end of the framebuffer. It saves frames to `scripts/host_test/shots/`.
