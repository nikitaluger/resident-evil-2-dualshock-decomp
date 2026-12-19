# Resident Evil 2: Dual Shock Version (PS1) — Decompilation

A matching decompilation of the US Dual Shock release of *Resident Evil 2* for the
PlayStation, written in C and compiled with the game's original Psy-Q toolchain
(**gcc-2.7.2-psx**) until the output is byte-identical to the retail executable.

The work was done with [decompdecomp](https://github.com/RetroReversing/decompdecomp):
AI agents drafted C attempts, and decompdecomp's byte-for-byte judge kept only the ones
that matched.

## Layout

Each disc is its own saved decompdecomp project:

```
disc1/       Disc 1 project (see disc1/README.md)
disc2/       Disc 2 project (see disc2/README.md)
sync.sh      refreshes disc1/ and disc2/ from the working projects
hooks/       optional git hooks
```

`disc1/` and `disc2/` are snapshots of the working projects. Before committing
new decompilation or polish work, run `./sync.sh` and commit the result.

To have that happen automatically, enable the pre-commit hook once per clone:

```sh
git config core.hooksPath hooks
```

It refreshes both snapshots on every commit and stops the commit if they were
stale, so you can review and stage the refreshed files. Bypass it with
`git commit --no-verify`.

A project folder holds the matched C for every function, the best attempt for the ones
still open, the shared headers, the project's notes and its verification record. It holds
no game data: no executable, no assets, no disc image.

## How to open a disc

1. Get your own copy of the game.
2. In decompdecomp, choose **New project → Open a saved project**.
3. Pick `disc1/` or `disc2/` and point it at your copy of the game.

decompdecomp checks it is the same game and re-judges every saved function: a match
counts because it matches, not because a file says so.

## Progress

| Disc | Matched | Completion | Set aside |
|------|---------|------------|-----------|
| Disc 1 | 1,905 / 1,905 | 100% | 98 |
| Disc 2 | 1,848 / 1,929 | 95.8% | 71 |

Numbers follow the snapshots at the last commit; each disc's own README has
the detailed counts.

![Disc 1 completion treemap](disc1/decompdecomp-progress.svg)

![Disc 2 completion treemap](disc2/decompdecomp-progress.svg)

Green: matched. Gold: attempted. Grey: open. Red: set aside.

## Credits

- [bio2-ds](https://github.com/MeganGrass/bio2-ds) by MeganGrass, used as a byte-match
  oracle for verification. This repository is not a fork of it and does not include its
  source.
- [decompdecomp](https://github.com/RetroReversing/decompdecomp), the decompilation
  tool the project was built with.

## Legal

*Resident Evil 2* is © Capcom. This repository ships code only: no executables, assets,
textures, audio, video or disc images. You must own the game to run or verify anything
here. See [NOTICE](NOTICE).
