# Super Puzzle Bobble Collection decompilation (Korea, Disc 1)

A byte-matching decompilation of **Super Puzzle Bobble**, PlayStation 2, as it stands on Disc 1 of the Korean *Super Puzzle Bobble Collection*, SLKA-15043.
All of the game's own code was built unoptimised and with debug info, so types, names, source files and lines are the originals.

**Progress: all 945 functions** of the game's own code compile to the original's bytes, 827,144 of 827,144. `src/` has all 209 files: 52 with functions and 157 with data only.

NOTES.md says what the code revealed, how the compiler was found, and what is still open.

No executable, picture, sound or other file of the game is in this repository, and neither is a compiler. You need your own copy of the game. The levels and texts that stand in its code are here, because the
source doesn't match without them. They belong to their owners. This is an unofficial project, not connected with the game's developer or publishers.

The American *Super Bust-A-Move* (SLUS-20115) has 94% of its code in common with this program, but no debug info.

## Setup

1. Put the disc's `SLKA_150.43` in `orig/`. SHA-1: `b3a499744ef18fef7f65086d1c8e29c9f0a35ac8`
2. Get `ee-gcc2.9-991111-01` from [decompme/compilers](https://github.com/decompme/compilers), in a folder of its name under `~/ps2-compilers`. For another place, change "compilers" in
   `config/toolchain.json` or set `HH_COMPILERS`. It is a Linux program. The scripts are written for Windows and run it in WSL; plain Linux isn't tested.
3. `python tools/extract.py`, then `python tools/build.py --types`: all 2,840 layout checks must pass.
4. Build the C tools with the host `gcc` in WSL: `wsl.exe -e make -C tools`. They go to `build/bin/`.
5. `bash tools/draft_measure.sh` from Git Bash (about 30 seconds). It writes the drafts to `build/draft/src`, compares them and prints the score.

You need Python 3.9 or later. `pip install capstone` adds instruction text to the listings.

## Working on a function

```
python tools/show.py initSlavePad                       # prototype, locals, original source lines and instructions with names
python tools/show.py pad.c                              # a file's variables and functions, in order
python tools/compare.py --todo 20                       # the smallest functions still to do
python tools/compare.py                                 # the gate: build what changed and compare everything
```

The C tools run in WSL. From PowerShell, put `wsl.exe -e` in front:

```
build/bin/draft initSlavePad                            # a first draft in C; also FILE.c, or all -o DIR
build/bin/match initSlavePad                            # compile, compare, and show what differs by statement (-a: every instruction)
build/bin/match pad.c                                   # one line for each function in the file
build/bin/near initSlavePad                             # near-twins in this game
build/bin/rules                                         # check src/ against the source rules (exit code 1: a [match] rule is broken)
```

- Below a MATCH, `structure:` means that the bytes are right but the original was written in another form. Settle those that show another structure, such as an `else` or a value in a declaration, before a function is finished. Missing braces and line breaks are layout. NOTES.md lists the 590 that are left, and why they stay.
- `DECLARE` lines are about variables: size, contents, static or not. They are the only check of the 157 files without functions.
- `CONSTANTS` lines, only from `compare.py`, are about the constants of a file as a whole.
- In a draft, `??` marks something it doesn't express.
- To use another source folder: `match -s DIR`; `HH_SRC` for `near` and `rules`; `HH_SRC` and `HH_BUILD` for `compare.py`.

A function counts as matched when its length and every instruction are identical, every address points at the same function, variable or constant as in the original, and it declares
the same static variables. It must also pass the [match] rules (`rules`); until then it is MATCH-PENDING.

## Compiler

| | |
|---|---|
| Compiler, assembler | Sony `ee-gcc 2.9-991111-01`, C, without any workaround |
| Flags | `-O0 -g -G8 -fno-common`; assembler `-g -G8` |

NOTES.md has the test of the releases. The `-dtls13010` build of the same release gives the same matches.

## Layout

| Path | |
|---|---|
| `src/` | the decompiled C, in one folder like the original's `k` |
| `include/types.h`, `constants.h`, `romfiles.h`, `functions.h`, `globals.h`, `const.h`, `title.h` | generated from the debug info; don't edit |
| `include/library.h` | the library functions that the game calls, and our macros. Written by hand |
| `config/` | the compiler settings, and generated lists of functions, variables and symbols |
| `tools/` | extraction, build, comparison, drafts and the rule checker. `tools/game.h` and the top of `tools/stabs.py` have what is particular to this game |
| `docs/idioms.md` | which C gives which instructions |
| `notes/recorded-enums.txt` | the recorded names of the game's numbers, with the files that have them |
| `NOTES.md`, `AGENTS.md` | what is known and open; the source rules |

## Is the comparison to be trusted?

`build/bin/mutate` plants a mistake in the matching functions and compares again. Five rounds with all 945 functions matching (2026-12-24) planted 3,070 mistakes that compile, and 18 of them still matched. All were read, and none is a
hole. Most compile to the same code, such as `while (2)`, the size in a pointer cast or `prim - 0` for `prim + 0`; one was cancelled out by another planted mistake in the same file, which was noticed.

The self-tests of the tools are in [Hard Hitter Tennis](https://github.com/lemiur/hard-hitter-tennis-decomp), where the tools come from.

## Not done yet

- The game was never run for this project. What the comments say about it comes from reading the code.
- There is no link step: functions are compared one by one, and no complete executable is built.
- The bytes don't check whether a recorded name for a number has the right meaning. Some numbers are left, among them the levels in `map.c`.
- `match -l` prints 590 `structure:` notes: nearly all are about braces and line breaks, nine are unexplained. NOTES.md has the table.
