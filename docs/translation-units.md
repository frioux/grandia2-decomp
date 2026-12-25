# Proposed translation units

Written by `tools/tu_boundaries.py`, which explains the evidence. A proposal: addresses
only, for naming and grouping source files by module. A unit may still hold several
original objects, and an entry marked "or earlier" starts somewhere at or before it.

## SLUS_201.94

2354 functions, 12 proposed units.

| Start | Functions | Bytes | Evidence |
| --- | --- | --- | --- |
| 00250000 | 517 | 38304 | start of the file |
| 002595A0 | 459 | 23856 | locality |
| 0025F2D0 | 216 | 70936 | locality |
| 002707E8 | 269 | 48000 | rodata (or earlier) |
| 0027C368 | 130 | 48040 | locality |
| 00287F10 | 56 | 6080 | locality |
| 002896D0 | 122 | 26568 | text |
| 0028FE98 | 76 | 18296 | locality |
| 00294610 | 75 | 16488 | locality |
| 00298678 | 147 | 49096 | locality |
| 002A4640 | 194 | 9376 | text |
| 002A6AE0 | 93 | 20032 | locality |

Padding that functions on both sides argue against (shared data addresses):
00272038 (rodata (or earlier); 2).

## FIELD.BIN

3471 functions, 15 proposed units.

| Start | Functions | Bytes | Evidence |
| --- | --- | --- | --- |
| 00178000 | 124 | 58664 | start of the file |
| 00186528 | 109 | 33960 | locality |
| 0018E9D0 | 4 | 4512 | locality |
| 0018FB70 | 25 | 5184 | locality |
| 00190FB0 | 542 | 214760 | locality |
| 001C5698 | 484 | 89344 | locality |
| 001DB398 | 4 | 976 | locality |
| 001DB768 | 135 | 28816 | locality |
| 001E27F8 | 723 | 147232 | rodata (or earlier) |
| 00206718 | 17 | 3384 | locality |
| 00207450 | 14 | 664 | locality |
| 002076E8 | 9 | 616 | locality |
| 00207950 | 629 | 87584 | locality |
| 0021CF70 | 336 | 52104 | locality |
| 00229AF8 | 316 | 51336 | locality |

## BATTLE.BIN

681 functions, 9 proposed units.

| Start | Functions | Bytes | Evidence |
| --- | --- | --- | --- |
| 00108000 | 4 | 80 | start of the file |
| 00108050 | 1 | 640 | text |
| 001082D0 | 1 | 384 | text |
| 00108450 | 99 | 38792 | text |
| 00111BD8 | 7 | 9088 | rodata |
| 00113F58 | 51 | 18224 | rodata (or earlier) |
| 00118688 | 61 | 36664 | locality |
| 001215C0 | 423 | 255864 | locality |
| 0015FD38 | 34 | 6760 | locality |

## GR2TITLE.BIN

289 functions, 2 proposed units.

| Start | Functions | Bytes | Evidence |
| --- | --- | --- | --- |
| 00178000 | 218 | 52888 | start of the file |
| 00184E98 | 71 | 11112 | locality |

## GR2MOVIE.BIN

48 functions, 1 proposed units.

| Start | Functions | Bytes | Evidence |
| --- | --- | --- | --- |
| 00108000 | 48 | 12864 | start of the file |

## ENDING.BIN

183 functions, 1 proposed units.

| Start | Functions | Bytes | Evidence |
| --- | --- | --- | --- |
| 00178000 | 183 | 31184 | start of the file |

## COPYLOGO.BIN

13 functions, 1 proposed units.

| Start | Functions | Bytes | Evidence |
| --- | --- | --- | --- |
| 00108000 | 13 | 2176 | start of the file |
