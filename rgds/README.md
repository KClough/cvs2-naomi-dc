# Capcom vs. SNK 2 on the RG DS Plus

A build of [gibletto's Capcom vs. SNK 2 port](https://github.com/gibletto/cvs2-naomi-dc) for the Anbernic RG DS Plus running
[BananaOS](https://github.com/Bananalinux/BananaLinux), as a Ports entry on the top screen. The decompilation and the port
are gibletto's work; this adds a build for the handheld, the changes below and a launcher. Tested on the RG DS Plus only.
Its source is the `rgds` branch of [KClough/cvs2-naomi-dc](https://github.com/KClough/cvs2-naomi-dc/tree/rgds/rgds). gibletto
doesn't support this build: please don't take problems that only it has to the original project.
**Report problems with this build [here](https://github.com/KClough/cvs2-naomi-dc/issues).**

**No disc, ROM or save is included.** You need your own copy of the game.

## Install

1. Download `cvs2-rgds-v...zip` from [Releases](https://github.com/KClough/cvs2-naomi-dc/releases).
2. Unzip it into the top folder of the SD card that holds BananaOS, the one with the `roms` folder in it. If your computer
   asks about the `roms` folder, choose to merge, not to replace: replacing it would delete the games in it.
3. Add your game, one of these:

   - the arcade set in `roms/ports/cvs2-rgds/roms/cvs2/`: `gdl-0008.chd` (US) or `gdl-0007a.chd` (Japan), and `cvs2.zip` or
     `cvs2gd.zip`;
   - or your Japanese Dreamcast disc (T-1249M) in `roms/ports/cvs2-rgds/disc/`: CHD, GDI or CUE with its tracks.

4. Put the card back and start **Ports > Capcom vs. SNK 2 (RG DS Plus)**. If it isn't there, restart the handheld. Without a game in place, it
   says on the screen what goes where.

The first start unpacks a CHD once (about 400 MB more on the card). The screen stays black while it does, for some minutes with a
disc, so leave the handheld on and charged.

The game has also been offered to the BananaOS Store. Until it's accepted there, install it by hand as above.

**Update:** close the game and unzip the new version the same way, merging the folders. Your saves, `cvs2.cfg` and game
files stay, since the zip has none of them.

**Remove:** delete the folder `roms/ports/cvs2-rgds` and `roms/ports/Capcom vs. SNK 2 (RG DS Plus).sh`. Your saves and game files are in that folder, so
copy what you want to keep first.

## Controls

Select = coin (arcade), Start = start, Back = the port's menu. To quit: Back, R1 for SETTINGS, EXIT THE GAME. (Up to release
0.1.1, Select + Start quits too.)

## Move list on the lower screen

Since release 0.2.0, with the US arcade disc (`gdl-0008.chd`). During a match the lower screen shows the moves of the fighter
you play, in your groove and with the handheld's buttons as you have set them. Tap its right half for the next page, its left
half for the one before. Outside a match it is black. MOVE LIST in the menu's DISPLAY page turns it off.

The letters, portraits and groove signs are read from your own disc as the game starts: nothing to prepare, and the build doesn't
hold them. With the Japanese arcade disc or the Dreamcast disc there is no list yet, and the lower screen stays black.

## What changed from gibletto's 1.1.2

- The handheld's Back button opens and closes the port's menu, in place of Select + R1 and L3 + R3 (`ports/port/sdl/input_sdl.c`).
- CRT LOOK, in the menu's DISPLAY page: scanlines and a light mask over the picture, off, light or strong. It starts off
  (`crt_look` in the .cfg; `ports/port/sdl/crt_gl.c`).
- The move list on the lower screen (`ports/port/sdl/movelist.c`, `movelist_rgds.inc`; `move_list` in the .cfg). The moves are the
  game's own lists (`src/dc/pause.c`) with English names, made into `ml_data.h` by `python3 rgds/movelist/gen.py`.
- `CVS2_SNDQUEUE` in the environment, 1.5 to 8: how many frames of sound are kept queued, for trying out.
- SDL 3.4.22 is built with `sdl-alsa.patch`: the speaker accepts 44100 Hz but plays it at 48000, which made the sound 9 %
  fast and full of gaps. The launcher asks for 48000 (`SDL_ALSA_RATE`).
- The game is a 32-bit program and BananaOS has no 32-bit libraries, so `rt/` carries them (Debian 13's glibc, Mesa and
  ALSA). Only Mesa is changed: `mesa-tiler-patch.py` gives this GPU finer tiler bins, as newer Mesa does. `rt/SOURCES.txt` lists the packages and their sources, `rt/licenses/` their licences.

It draws at 640x480, scaled to 1024x768. Measured in fights with the US arcade version: 59.9 pictures a second
of 59.94.

## Build

You need Docker. Run `rgds/build.sh`; it writes the release zip in `rgds/out/`. The program only runs from
`/roms/ports/cvs2-rgds`, because the path of its libraries is part of it.

## Licence

GNU AGPL-3.0 (`LICENSE`), as gibletto's project; it covers the contributors' own work only, see `NOTICE.md`. The names and
characters belong to Capcom and SNK, who have nothing to do with this.
