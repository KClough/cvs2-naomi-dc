# Capcom vs. SNK 2 on the RG DS Plus

A build of [gibletto's Capcom vs. SNK 2 port](https://github.com/gibletto/cvs2-naomi-dc) for the Anbernic RG DS Plus running
[BananaOS](https://github.com/Bananalinux/BananaLinux), as a Ports entry on the top screen. The decompilation and the port
are gibletto's work; this adds a build for the handheld, the changes below and a launcher. Tested on the RG DS Plus only.
Its source is the `rgds` branch of [KClough/cvs2-naomi-dc](https://github.com/KClough/cvs2-naomi-dc/tree/rgds/rgds). gibletto
doesn't support this build: please don't take problems that only it has to the original project.
**Report problems with this build [here](https://github.com/KClough/cvs2-naomi-dc/issues).**

**No disc, ROM or save is included.** You need your own copy:

- the arcade set in `roms/ports/cvs2-rgds/roms/cvs2/`: `gdl-0008.chd` (US) or `gdl-0007a.chd` (Japan), and `cvs2.zip` or
  `cvs2gd.zip`;
- or your Japanese Dreamcast disc (T-1249M) in `roms/ports/cvs2-rgds/disc/`: CHD, GDI or CUE with its tracks.

The first start unpacks a CHD once (about 400 MB more on the card); the screen stays black while it does, for
some minutes with a disc. Saves and `cvs2.cfg` stay beside the program and survive updates.

Controls: Select = coin (arcade), Start = start, Back = the port's menu, Select + Start = quit.

## What changed from gibletto's 1.1.2

- The handheld's Back button opens and closes the port's menu, in place of Select + R1 and L3 + R3 (`ports/port/sdl/input_sdl.c`).
- Select + Start quits, since the handheld has no keyboard (same file).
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
