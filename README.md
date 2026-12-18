# Homeland Remaster

[Italiano](README.it.md)

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/xsauroxplayer)

A remaster of **Homeland: The Stone of Night** (DragonLore, 2000, published by Spiderweb Software), the
real-time fantasy role-playing game by Steven J. Morris. It runs on Windows 10 and 11 at your screen's
native resolution, with HD graphics, smooth movement, a complete Italian translation, new content and
many fixes, and it plays the original story from start to end.

![A conversation at the start of the game](docs/screenshot-talk.png)

## Thanks to Steven J. Morris

This remaster exists because **Steven J. Morris**, the author of Homeland, kindly gave us the game's
original source code and allowed us to do whatever we want with it. Everything here is built from his
sources: no decompiling, no guessing. Thank you, Steve!

## About the game

You are Korr, a young farmhand in the village of Whitewater, with your dog Kaleb at your side. A
mysterious woman's job offer pulls you into a quest across six chapters: the Stone of Night, the four
elemental tests of Lauriston, the Citadel of Light, the frozen north, the desert of the Winds and the Isle
of the Dead. Combat is real-time with pause, magic is built from syllables of the four elements, and the
world is full of people to talk to, books to read and secrets to find.

The original game was released in 2000 for Windows 95/98 and has been hard to run for years: it needs
640x480 full screen, 16-bit DirectDraw, a CD-era installer and the registry.

| | | |
| --- | --- | --- |
| ![Title screen](docs/screenshot-title.png) | ![Whitewater](docs/screenshot-town.png) | ![The Depths](docs/screenshot-depths.png) |

## Download and play

1. Download `Homeland-Remaster.zip` from the [latest release](../../releases/latest).
2. Unzip it anywhere (no installation, nothing is written outside the folder).
3. Run `Homeland Remaster.exe`. The start window chooses language, screen, scale, HD graphics and difficulty;
   tick "don't ask again" to skip it next time (hold Shift while starting to see it again).

The complete player's manual is in the folder: `Manual.html` (English) and `Manuale.html` (Italian).

## What's new

**Screen and graphics**
- Native resolution, widescreen included, with sharp integer scaling; the scale decides how much of the
  map you see. Windows (talk, inventories, trade) open in the middle of the map.
- HD graphics: characters, monsters, items, floors, walls, portraits, icons, windows and lettering at twice
  the original resolution, upscaled with Real-ESRGAN and corrected to the original colours. The original
  graphics are one click away.
- Up to 60 frames a second in step with the display (the original drew 16), with the game running at
  exactly its original speed.

**Playing**
- Complete Italian translation: dialogues, books, quests, journal, interface and the words drawn in the
  pictures. English is the original text.
- Quest journal (J): what you found out and the quests you were given, region by region.
- World map (M): every place the party has seen.
- Automatic save at every change of map, saves showing place and date, difficulty levels (easy, normal,
  hard), a fast-speed key (V), answers chosen with the number keys, mouse wheel scrolling, configurable
  keys.

**New content**
- The Depths: a dungeon generator the developers left unused now leads, from the Catacombs of Lauriston,
  to an endless maze that changes at every visit, with guardians every fifth level and four unique items.
- A new quest: Maela and Master Odran's journal.
- 27 spells whose names were in the game but were never written now work, discovered by practice.
- Four people from the dialogues that nobody ever placed on the map are now there; companions and
  townsfolk have more to say.
- The developers' world editor, hidden in the game, can be opened with F12 (`Editor=1`).

**Fixes**
- The volcano worlds and the Guardian's land at the end of the game no longer crash (loading a demon wrote
  instead of reading).
- Spells keep running after loading a game; Petrify, Telekinesis, magic armour, protection from magic and
  Mind Sense work as meant; people pushed aside no longer vanish at the next save; Esc during a movie no
  longer closes the game; several other faults that could spoil a save or close the game.
- The movies (Cinepak) are decoded by the game itself: no codec to install, also in the 64-bit build.

## Settings

Everything is in `Homeland.ini` next to the game; the start window and the in-game options write most of
it. Some keys:

| Key | Meaning |
| --- | --- |
| `Language` | `en` or `it` |
| `ScreenWidth`, `ScreenHeight`, `ScreenScale` | resolution and scale |
| `HDCharacters` | `1` HD graphics, `0` original |
| `Difficulty` | `0` easy, `1` normal, `2` hard |
| `AutoSave` | `0` turns the automatic save off |
| `FastSpeed` | speed of the V key, `2` to `4` |
| `FrameRate` | frames a second, `16` (original) to `240`, default `60` |
| `Editor` | `1` lets F12 open the world editor |
| `[Keys]` | move any action to another key, e.g. `Status=Z` |

The manual lists them all.

## Building

Requirements: Visual Studio 2022 with the C++ desktop workload (MFC included), Python 3 with Pillow and
numpy for the tools, 7-Zip for the release zip.

- `build.bat` builds the game (`build\x64\Release\Homeland.exe`) and the start window
  (`build\launcher\x64\Release\Homeland Remaster.exe`).
- The game data (maps, pictures, sounds, movies) is not in the repository: take the folder of the release
  zip, put it in `run\` and copy the new `Homeland.exe` there as `HomelandRemasterGame.exe`.
- `python -I tools\lang.py build run en` and `... run it` make the scripts, interface texts, translated
  pictures and manuals of each language.
- `tools\make_dist.ps1` builds `dist\Homeland-Remaster.zip` from `run\` and the build output, and fails
  if a required file is missing.
- `tools\hdui.py` and `tools\hdsprites.py` made the HD pictures (Real-ESRGAN, run on the CPU).

For testing, `tools\playtest.py` runs the game on a hidden desktop with scripted keys and screenshots,
and `HOMELAND_*` environment variables (described where the sources read them) turn on logs, frame
dumps and shortcuts.

## How it was made

The remaster was made by XSauroxPlayer with the help of Claude (Anthropic's AI) as a coding assistant,
working on Steven J. Morris' original sources. Every change was tested in the game, but not every line
was reviewed by hand: if you find a problem, please open an issue.

## License

The remaster's own work (changes, new code, tools, translations) is under the MIT license, see
[LICENSE](LICENSE). Homeland's original source code, art, music and data belong to Steven J. Morris and
their other rights holders, and are shared here with the author's permission.

## Support

If you enjoy this work, you can support me on Ko-fi:

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/xsauroxplayer)
