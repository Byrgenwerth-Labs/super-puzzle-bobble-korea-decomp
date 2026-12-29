# Notes

## What the machine drafts reach

Drafts as `tools/draft.c` writes them, compared with the retail game (2026-12-24). They were the starting point of `src/`.

| Function size | Functions | Drafts that match |
|---|---|---|
| under 256 bytes | 451 | 427 (95%) |
| 256 to 1,023 bytes | 297 | 217 (73%) |
| 1,024 bytes and up | 197 | 84 (43%) |
| **all** | **945** | **728 (77%)**, 327,052 of 827,144 bytes, 39.5% |

- 723 of them pass the [match] rules. The others are four with `SAVE_RA`, which wasn't settled yet (see "Forms that only the bytes explain"), and putUniverse, whose draft adds 0 to an address.
- Every function matches in 12 of the 52 files: cdsearch.c, dumptag.c, efftbl.c, libdisp.c, libg.c, libuseful.c, libview.c, main.c, pmenu.c, scc.c, solid.c, t_math.c.
- 5 drafts don't compile: InitBG, checkChainReaction, game, goCmpThread, initBubbleWork.
- The drafts of all 209 files declare every variable as the original does, contents included: no `DECLARE` line. The constants differ in five files: libfile.c, object.c, player.c, sound.c, tim2.c.
- Mistakes planted in the matching drafts (`mutate -r 11`): 404 that compile, 401 noticed. The three others don't change the code: `while (2)` twice, and the size in a pointer cast.

## The program

- 52 files with functions, from two copies of one folder, `k`: one has the game, the other the libraries, with names in `tt`. No file name occurs in both, so `src/` is flat.
- 157 files with data only. The `*rom.c` are lists of files on the disc (`RomList`, `RomFile`), not the graphics and sounds themselves. map.c has the levels.
- `task.s`, the task system, and the vector unit's program (`lib_vu1_start`) are assembly. They are declared in `library.h` and not counted. The vector unit's program is in `vu/`.
- Super Bust-A-Move (USA, Europe) is the same game without names. The American release has 94% of its code in common with this program; 96% and 95% of the two releases' code have a namesake here. Neither was looked at further.

## The compiler

The drafts, compiled with every release of the 2.9 family that is installed, and with 2.96. "Lost" are matches that 991111-01 has and the other release doesn't. No release has a match that 991111-01 lacks.

| Compiler and assembler | Drafts that match | Lost |
|---|---|---|
| **2.9-991111-01** | **728** | in use |
| 2.9-991111a, assembler of 991111-01 | 720 | 8 |
| 2.96, assembler of 991111-01 | 37 | 691 |

The next three were measured shortly before, when 991111-01 had 724:

| Compiler and assembler | Drafts that match | Lost |
|---|---|---|
| 2.9-991111-01-dtls13010 | 724 | 0 |
| 2.9-991111 | 707 | 17 |
| 2.9-990721, assembler of 991111-01 | 570 | 154 |

- 991111-01 explains by itself the `nop` that stands between `mtc1` and `swc1` in ttRotMatrix (its assembler) and the code of brayAngle and others (its compiler). So it may well be the original's.
- Floats become ints with `cvt.w.s` (116 places). The setting `"ints": "call"` of MTV Music Generator 2 isn't needed here.
- `-O0` for all files: each of the 945 functions has a frame pointer.

## What this game taught the draft tool

Each was compiled in small tests or measured on all drafts, and none lost a match, here or in MTV Music Generator 2. docs/idioms.md has the forms.

- A jump to the exit of an endless loop is `break;`, also when a statement stands before it on the block's own line.
- 2.9 marks every nested block in the debug info, right behind the records of its variables. The tool now takes these marks first.
- Every variable set on the line of a `for` belongs into its head: `for (i = 0, sd = slaveData; ...)`.
- A function whose last statement has no jump behind it has no `return` there, whatever its type says.
- `for (;;)` has no jumps at its head; `while (1)` has two.

## Status, 2026-12-24

- `src/` has all 209 files, and all 945 functions match: 827,144 bytes, 100%. The forms that the line records show are settled, except for layout and nine notes without an explanation (see "The `structure:` notes that are left"). `compare.py` and `rules` exit with 0; no `DECLARE` and no `CONSTANTS` line is left. `notes/open/` is empty.
- Nothing was run. A name or a description that says what is on the screen comes from reading the code.

## What the finished functions taught

docs/idioms.md has the forms. The two questions that stood here under "Open" are answered:

- **attract.c, 8 functions:** the lone `nop` is a label that nothing jumps to. The compiler puts a `nop` before every label of the source, and nothing else gives one without a line. The labels are called `start` here, and `end` in endingDemo;
  their names left no trace.
- **The place of `SE_ON`'s `r` on the stack** depends on the braces around it. `if (x) SE_ON(n);` and `if (x) { SE_ON(n); }` give it other places, and so do `} else if` and `} else { if`. Where the bytes ask for the form without braces, a
  `RULE-EXCEPTION: R35` says so (bubble.c, field.c, next.c, option.c, player.c).
- **Tables that the DMA reads are aligned** by an attribute: 16 for register lists, 128 for the palettes of player.c and the structures of the sound driver. The gaps between the variables show it. `compare.py` finds a missing one only among the
  constants (`CONSTANTS`, "bytes are missing at the end"). The variables in .data and .bss were checked once, by hand: only pad_dma_buf1 (libcon.c) stands 256 bytes further on than ours, and nothing says why.
- **Addresses in tables of int** (sound.c, field.c, sel.c, player.c): the draft wrote them as plain numbers, and the bytes agree. They are `(int) RF_sndcom` and the like now. A number between 0x100000 and 0x5A0000 in a new draft deserves a look.
- **malloc in libmem.c had no prototype:** its result is an int there, which saves a `move`.

## The names of the numbers

The debug info has 212 enums without a tag. `extract.py` writes the 192 that several files share: 39 to `include/constants.h`, and the 153 with the files of a collection to `include/romfiles.h`.
An enum that one file has alone is declared in that file, except `Rom_bgrom_...` (bgrom.c) and the `__no_type_class` of the compiler's own headers (ascii.c), which nothing uses. `O_RAC_...` is in `types.h`. `notes/recorded-enums.txt` lists all of them, with the files.

- 842 of the names stand in about 3,100 places of 30 files. Each was assigned by what it belongs to (a member, a parameter, a variable, the index of an array), never by its value alone. The names bear each other out: motherTask runs in `TGROUP_MOTHER`
  with `TPRIO_MOTHER`, `prio_FIELDBUBBLE_COVER` gets `PRIO_FIELDBUBBLE_COVER`, and the numbers that the code gives a member are exactly those that the enum has. The bytes don't check a name.
- **ballRc isn't in the order of RF_ballrom.** `bubbleRomTbl0` translates: its values are `Rom_ballrom_...`, its places `Rom_c_...` and `Rom_0_...`, the names of bubble.c. The same holds for plRomTbl and `Rom_com_...` (player.c).
- **Left as numbers:** the levels in map.c (kinds of bubbles, but mixed with counts; the functions that read them do have the `NX_...` names); the picture numbers in the animation tables of player.c, sel.c and framee.c, because the table belongs to a character or frame that the row doesn't name;
  two places in effect.c that use names of bubble.c; and the depths in sel.c and attract.c, where the names with these values belong to other screens.

## Forms that only the bytes explain

- **`SAVE_RA`** (in these six only): ttMalloc, ttMemalign, ttFree, ttAdd2OT, freeRomCtrl and freeRomCtrl0 store the return address in a variable, `sw $ra, 0($v0)`. C doesn't give that instruction:
  `__builtin_return_address(0)` loads the address from the stack, and a variable bound to `$31` would have a record of its own in the debug info, where the original has only `_ra` and `ra`. `rules` accepts the macro only where the original
  has such a store, and no other text.
- **`do { ... } while (0)`** as a block to break out of (dispPlayer, checkBubbleToBubble). Both jumps at its end have the line of the closing brace. Rule R17 allows it in these two only.
  `for (;;) { ... break; }` gives the same bytes, but leaves a `structure:` note. `while (1)` doesn't: 19 and 5 instructions differ.
- **The five `nop`s before the branch** in the assembly of ttWaitDMA and ttWaitVU1 aren't proven: the assembler fills such a short loop itself, so none to five written ones give the same bytes. Six don't, and neither does one `nop` fewer behind the branch.
- **A case label inside an `if`** of the switch: moveAnm (attract.c), PutCharacter (sel.c), clearDemo (next.c).
- **Loops on one line with the loop around them** (optCtrlTask, 4 places): each has a `nop` that a loop on a line of its own doesn't have.
- **A `(long)` around the right side of `+=` and `|=`** (dispPlayer, registFieldHit): without it the compiler joins the constants of both sides. That it was a cast to long is a guess.
- **Empty arms** of `if` where the test is in the code: the comment "nothing under this test in the release" marks them.
- `*(&controller[i].rawData2) = ...` in slavePad (pad.c): the address is computed first, as for a pointer.
- `if (0)` in bootCD and playRoundCommon: the original has no code for it, but the constant "AUTO DETECT" in the one, and in the other a block with a variable `padrj` in the debug info.

## The `structure:` notes that are left

`match -l` prints 590 of them, in 189 functions that match (2026-12-24; it was 768 in 223). What showed another structure is settled:

- **Values in declarations:** 176 variables in 140 blocks of 12 files, `int group = ...;`. Changed only where the lines show it: the original has no record for a declaration without a value there, and a second variable follows on the very next line.
  Not changed: `t_xp` (twice) and `acnt` in dispPlayer, which have room for a declaration of their own.
- **`else` in place of an early `return` or `continue`:** 15 functions. In selChar the `else` begins with a label, and the empty `if` is gone.
- **`} break;`:** the block of a `case`, or an inner `switch`, ends on the line of the `break`, 25 places. So the `break` stands behind the block, not in it. It explained the notes "every call in this block had a prototype".

| notes | what they show | why they stay |
|---|---|---|
| 276 of the 330 about closing braces | an `if`, `for`, `while` or `else` with one statement and no braces. They go when the braces go | our layout always has braces |
| 155, `else if` | a line break between `else` and `if`. They go with it | layout |
| 18 of the 19 "no declaration in this nested block" | several variables on one declaration line. They go with it | layout |
| 54 of the 330, and 46 "no closing brace before the `else`" | an arm with several statements on one line, as in rotateGM: four assignments and the jump have line 3869. Read in 4 places | one statement a line is our layout |
| 22 "two statements" | 19 are one call over several lines, without a prototype; 2 are the assembly of ttWaitDMA and ttWaitVU1 | one declaration for each function (R1, R2) |
| 5 "every call in this block had a prototype" and 4 "a declaration that leaves no variable" | unexplained: InitBG, initBubbleWork, dispMBubbleWork, checkBubbleToBubble, dispPlayer | the code is the same |
| 10 others | 2 empty `if`s (mcard.c: the opposite condition without the empty arm gives other instructions), 3 parts of a `for` (GetGradation), and single ones | |

The rows that say "go" were tested: a script changed the form in a copy of `src/`, and `match -l` counted again; all 945 functions matched there.

## Mistakes of the original

Marked with `BUG:` in the source.

- initPlayerRomCtrl (player.c): the loop has no braces, so only its first statement repeats.
- setActuatorWithSync (act.c): `wid < 0` with an unsigned wid is never true.
- ttClearFrameBuffer (libdevice.c) clears four times the size of its buffer.
- checkFrameBufferSize (snapshot.c): its loop never runs.
- ttDrawPrim (libuseful.c) takes psm for the format of the palette. ttMoveImage sets DSAX twice.
- loadRomFile0 (trans.c) reads fa_bit before it is set.

## Open

- FUNC_TBL.func is recorded as `int`, and game() calls it.

## Not checked

- The prototypes in `library.h` were written from knowledge of the libraries. A match confirms the number of parameters and their kind, not more. What the parameters of the task functions mean is a guess.
