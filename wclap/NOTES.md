# Cocoa Delay

A WCLAP port of [Cocoa Delay](https://github.com/tesselode/cocoa-delay) by Andrew Minnich (MIT). It is not an official build.

It is made from the newest commit, 3aa3a62 of July 2023, version 1.0.1. The release v1.0 is two commits older: it says "Low cut" and "High cut" for the two
filters, which is the wrong way round. Sound, parameters and presets are the same.

Build: `scripts/build-port.sh ../cocoa-delay` in `circuit-forge`. It needs the submodule `iPlug2`, but none of iPlug2's own.

## What was changed

- The original is written for WDL-OL, an older iPlug that is no longer maintained. Its successor iPlug2 can run in a page, so the plugin uses that now. The changes are in the
  editor's code, the names of functions and the way a curve is given to a parameter. Names, ranges, curves, defaults and texts of the parameters are the same. The project
  files for WDL-OL are still there but no longer work with these sources.
- New is the menu "Presets" at the top left, with the original's seven. There, the host offers them, and web hosts don't. A click sets the parameters, so it is part of a
  session and can be automated.
- A sample that is no finite number counts as 0. Input, delay line and output are limited to 40 dBFS. Feedback at 100 % could grow beyond any limit before.
- After a reset nothing of the old sound is left. The filters and the drive kept theirs, and a sample that is no number stayed in them for good.
- The filter mode is read at the start of a block, not set by the thread that loads a session.
- Without a tempo from the host it is 120 bpm.
- In `Util.h`, three short functions that came from web pages without a clear licence are written anew, with the same results. The random numbers of the drift have 32 bits everywhere,
  as in the original on Windows.

## What works

The kit's checks in Chromium, Firefox and WebKit pass. The editor was compared by eye with the original's picture, `images/screenshot.png`, which shows v1.0 and its
old labels. Using every control, the preset menu, loading states and long sessions are still to be tested.

The sound was compared with the original's sources, built natively for arm64: every parameter, all presets, random settings and moving parameters, 44.1 to 192 kHz, blocks of
1 to 1024 samples. 300 of 302 renders are identical to the bit; in the other two, the maths library rounds differently, which many iterations of the drive amplify.

## What to know

- The delay line is 10 s long. "1" at less than 24 bpm needs more and gives a shorter delay, as in the original.
- All instances in one module share the random numbers of the drift, as in the original.
- Not tested: the page in a native host, touch. Nobody has listened to it.

## Licences in the source tree

The plugin and its pictures are under MIT. The drive follows two plugins by Airwindows (MIT). iPlug2 and WDL have a zlib-like licence. The font of the menus is
Roboto (Apache-2.0), from iPlug2's examples.
