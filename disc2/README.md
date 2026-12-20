# Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2): decompdecomp progress

This is a saved decompilation project created with [decompdecomp](https://github.com/RetroReversing/decompdecomp).
AI agents were used during the decompilation; their C attempts were kept only when decompdecomp's byte-for-byte
judge accepted them as matches.

Want to start your own decompilation? Follow [RetroReversing's AI-assisted N64 decompilation guide](https://www.retroreversing.com/ai-assisted-n64-decompilation).

## Project details

<!-- decompdecomp:details:start -->
- **Game:** Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2)
- **Platform:** ps
- **Compiler:** gcc-2.7.2-psx
<!-- decompdecomp:details:end -->
<!-- decompdecomp:progress:start -->
- **Progress:** 1906 matching function(s), 25 best attempt(s)
- **Completion:** 1,906 / 1,906 functions (100.0%). 97 set aside, excluded from completion.
<!-- decompdecomp:progress:end -->

## What's in this folder

This folder is the whole of the work, and the only part of the project to share or keep in git. It holds no game
data: everything else in the project's folder was made from the game (the ROM, `asm/`, `assets/`, the build files)
and stays on your computer.

```
src/<function>.c      each matched function's C, byte for byte
best/<function>.c     the closest attempt so far at each function that doesn't match yet
include/common.h      the shared header every function is compiled with (common_<part>.h: a part's own)
decompdecomp.json     the game's fingerprint (its SHA-1, never the game), the compiler and its flags, the
                      functions' layout and names, instructions, which functions helpers take first, what agents
                      learned, who matched what
notes.json            the agents' notes on each function
verification.json     how each match was verified: its compiler, its inputs' checksums and their text
README.md             this file
```

## Continue on another computer

Open decompdecomp, choose **New project → Open a saved project**, then pick this folder (or paste its git
repository's address) and your own copy of the game. decompdecomp checks it's the same game and judges every saved
function again: a match counts because it matches, not because a file says so.

## Collaborate

This folder is the source of truth. Edit its C, headers, names, notes or settings and pull or merge contributions
here. decompdecomp picks up changes automatically and judges changed code again. Deleting a matched source reopens
its function. A missing draft file is restored from the last scored C. Keep git conflict markers out of these
files; unresolved conflicts pause synchronization.

<!-- decompdecomp:visuals:start -->
## Progress map

![Decompilation completion treemap](decompdecomp-progress.svg)

![Decompilation completion and function map](decompdecomp-function-map.svg)

Green: matched. Gold: attempted. Grey: open. Red: set aside. Functions follow address, then source unit and name order.
The images and tagged counts update on save. Keep project notes outside the hidden `decompdecomp` comment pairs to preserve them.
<!-- decompdecomp:visuals:end -->
