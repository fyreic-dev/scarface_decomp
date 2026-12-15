# The starter census

How far the starter that `agent.py packet` writes gets on each open PC function, and what stops it first.
Made by [`portal/scripts/starter_census.py`](../../portal/scripts/starter_census.py) (issue #435, section 2).
Each starter fix is judged by these numbers: bytes in place over the open list, before and after.

| File | What it is |
| :--- | :--- |
| `starter_census_2026-12-15.tsv` | Every open PC function below 0x00650000 on 15 December 2026 (1,774 functions, 939,994 bytes), from the two census halves of the research swarm, classed again by `starter_census.py` |
| `starter_census_sample300_2026-12-15.tsv` | The fixed sample, `--sample 300 --seed 1` (300 functions, 138,392 bytes), built and checked by `starter_census.py` on 15 December 2026 |

## The columns

`addr`, `size`, `matched` (bytes in place, from `agent.py check`), `total`, `class` (of the first block of
instructions that differs), `first_diff` (its offset in the game's function), `class_beyond_frame` (the
same with stack offsets, the frame size and the frame's own pushes and pops masked: what a frame fix would
expose next; `none` when nothing would), `flags` (the flag row that won), `subclass` (for `frame`, `eh` and
`other`), `detail` (the first instructions of the differing block, the game's | the rebuild's).

The classes are those of the census table in `docs/COMPILER_NOTES.md`, "The research swarm (15 December 2026)":
`frame` (stack layout: frame size, a frame against none, slot offsets, saved registers, aligned frame), `eh`
(exception frame), `float`, `missing` (a missing or extra instruction), `compile` (the starter does not
compile), `structural`, `order`, `register`, `other` (width, setcc against a jump, call against jump, a
wrong constant or callee), `switch`, `matched`.

## The numbers on 15 December 2026

The starters put 102,643 of the 939,994 open bytes in place (10.9%); 19 starters match as they are. In the
sample: 17,180 of 138,392 (12.4%), 7 match.

| Class of the first difference | Functions | Bytes blocked | Sample: functions | Sample: bytes blocked |
| :--- | ---: | ---: | ---: | ---: |
| stack layout | 773 | 417,092 (49.8%) | 131 | 61,880 (51.1%) |
| exception frame | 334 | 237,930 (28.4%) | 51 | 26,941 (22.2%) |
| a missing or extra instruction | 208 | 51,353 (6.1%) | 35 | 8,779 (7.2%) |
| the starter does not compile | 70 | 46,179 (5.5%) | 12 | 7,807 (6.4%) |
| structural | 138 | 31,416 (3.8%) | 25 | 5,202 (4.3%) |
| float/x87 | 79 | 22,363 (2.7%) | 16 | 5,600 (4.6%) |
| register choice | 76 | 14,694 (1.8%) | 8 | 1,194 (1.0%) |
| other | 37 | 8,269 (1.0%) | 8 | 2,696 (2.2%) |
| instruction order | 38 | 7,327 (0.9%) | 6 | 784 (0.6%) |
| switch or jump table | 2 | 728 (0.1%) | 1 | 329 (0.3%) |
| matched by the starter | 19 | 0 | 7 | 0 |

These differ from the table in `COMPILER_NOTES.md`, which the swarm's two scripts made, each with its own
lines. One classifier now classes both halves, by the block's first instructions: a block that opens with
`sub esp, N` is the frame, even when an `fld` follows (the old scripts counted about 90 of those as float),
and the saved-register set is always the frame (one old script counted it as register choice). A switch's
jump table that the check leaves untied is not a difference. "Matched" counts only starters that match;
the old table's 32 included functions matched by hand during the census. The bytes in place are the same.

The first half of the full file (0x00401010..0x004EEEA0) was checked without the check's notes being kept,
so "exception frame: both framed, table differs" can only appear in the second half; in the first half those
functions are classed by their first differing instruction. The sample was built again in full: it has the
swarm's bytes in place for all 300 functions, and its only class changes against the full file are 9 such
functions (frame to exception frame).

## Making them again

The sample, every time a starter fix is tried (about 6 minutes on two cores; needs the compiler and
`binaries/Scarface.exe`):

    python portal/scripts/starter_census.py --list reports/census/starter_census_sample300_2026-12-15.tsv --out work/census_sample.tsv --compare reports/census/starter_census_sample300_2026-12-15.tsv

`--list` with this file repeats the same 300 functions exactly; `--sample 300 --seed 1` picks them again
from the open list of the day, which drops functions matched since and takes others in their place. Every
open function: `python portal/scripts/starter_census.py --out work/census_all.tsv` (add `--resume` to carry
on after a stop). `--compare OLD.tsv` prints the functions and bytes that moved per class, the new matches
and every function that got worse; `--summary` prints the table above for any census TSV.

The full file was made from the swarm's own check results (study t0's `census_raw.jsonl`, study t1's
`results/*.json`) turned into `--raw` records and classed with `starter_census.py --from-raw`; building it
again from scratch takes the whole open list (`--out`, about 40 minutes).
