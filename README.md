**Looking for the PC source port? [Click here](https://github.com/2Jet2Set/Jet2PC).**

# Jet Set Radio Future, decompiled

All of it, back in source. Smilebit's game, their MUSASHI engine, the libraries it
shipped with, in C and C++.

**It builds the game.** Every one of its 7,735 functions compiles to the original bytes, and the whole thing links
back into the USA Xbox XBE byte for byte, down to the same SHA-256 as the retail disc.

Why Jet2: The build path is sitting in the header:
`D:\Jet2\Src\JetData\Jet2___Xbox_X_BOX_ReleasePresent\Jet2.exe`, 28 January 2002.

Shoutout KeybadeBlox and co, for their JSRF research and getting the decomp started. Their repo is [JSRF-Decompilation](https://codeberg.org/KeybadeBlox/JSRF-Decompilation), they don't want my AI slop in it.

<!-- progress: written by tools/commit.py -->
|  | Now |
| --- | ---: |
| Objects finished | 822 of 822 (100.0%) |
| Functions matched | 7,734 of 7,734 (100.0%) |
| AI slop functions | 166 |
| Other fake layout | 401 |
| Linked XBE bytes matched | 1,750,261 of 1,750,261 (100.0%) |
<!-- /progress -->

## What's in here

- `src/JSRF/`: the game. Skaters, cops, missions, graffiti, menus.
- `src/MUSASHI/`: Smilebit's engine. Rendering, sound, files, input.
- `src/CRI/`: CRI's ADX audio.
- `src/XDK/`: Microsoft's side. Direct3D, DirectSound, the CRT, USB.

## Docs

- [Compiler](docs/compiler.md)
- [Layout](docs/layout.md)
- [How Smilebit wrote code](docs/smilebit.md)
- [Building](docs/building.md)
- [What's open](docs/open.md)

## Proof

You need Windows 10 or 11 and an image of your own disc. Drop the `.iso` on `build.bat`, or run:

```text
build.bat "JSRF - Jet Set Radio Future (USA).iso"
```

The first run downloads what the build needs, about 170 MB, and checks each file against a pinned SHA-256: Python,
7-Zip and Microsoft's XDK 4361 (its compiler, and the Macro Assembler 6.15.8803 that shipped beside it). A few minutes
later:

```text
  .local\build\default.xbe
  SHA-256 fd19055756719893c466302809b433b785ecf5732df0441286f3f605f0f3ef9c
  Identical to the retail Jet Set Radio Future.
```

After the first run, `build.bat` alone rebuilds.
