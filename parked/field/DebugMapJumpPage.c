/* PARKED at score 710 (3340 bytes, disc 3340, .rodata matches). NUMBER_STRINGS
 * (110 to 118 behave alike: the function's literals are numbered further into the
 * original file) puts s7/s8 right. What is left is which register reload takes for
 * some spilled `lui`s (a0/v1/a2/v0), one -1 in the first list (`n / 8` should share
 * s4, the loop's) and the operand registers of the second list's id compare.
 *
 * Found:
 * - the cursor mark as a literal (STR_0023C508, shared with DebugProgramCallPage,
 *   so the same original file) scores 590 at any number, but emits the string in
 *   this file's .rodata: needs the two functions in one file.
 * - with that literal, plain njPrint for the D_00236534 print (instead of the s32
 *   cast) makes the reloads from there on right (score 1155, 4 bytes short).
 * - -1 in place of `none` makes `n / 8` share s4 but loses the a0 reload
 *   register at the head (reload's spill set is a2/v0/v1, the disc's has a0 too;
 *   with `none` it comes from reloading that -1). `while (found != -1)` with
 *   `if (found != none)` gives the disc's size (920 with literal and njPrint).
 * Ruled out: structs for the variables, s32-returning calls elsewhere, other forms
 * of the list index expression, head condition forms, the names of the globals. */
#pragma oldas
#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern s32 D_00236528;
extern s32 D_0023652C;
extern s32 D_00236530;
extern s32 D_00236534;
extern s32 D_00236538;
extern s32 D_0023653C;
extern s32 D_00236540[];
extern u8 *gSaveTimeOfDayPtr;
extern s32 D_00239ED0;
extern s32 *fldModelTable;
extern char gDebugProgramCursorMark[];
extern s32 D_00245890;
extern s32 D_00245894;
extern s32 D_002458C0;
extern s32 D_002458C4;
extern s32 D_002458C8;
extern s32 D_002458CC;
extern s32 D_002458D0;
extern s32 D_002458D4;
extern u16 gFieldMap;

s32 FieldGetState(void);
void FieldMapRequest(s32 map, s32 entry);
s32 FieldMapListGet(s32 index);
s32 FieldMapListNearestIndex(s32 map);
char *NoteLogNameGet(s32 value);

NUMBER_STRINGS(STRINGS_50("p0") STRINGS_50("p1") STRINGS_10("p2"))
NUMBER_STRINGS(STRINGS_50("p0")
               STRINGS_50("p1")
               STRINGS_10("p2"))
void DebugMapJumpPage(void) {
    s32 showStep = 0;
    if (gFieldPad->held & 0x200) {
        if (!(gFieldPad->held & 0x10000)) {
            if (D_00236534 != 2) {
                if (gFieldPad->pressed & 0x10) {
                    D_00236528--;
                }
                if (gFieldPad->pressed & 0x20) {
                    D_00236528++;
                }
                if (D_00236528 >= 6) {
                    D_00236528 = 0;
                }
                if (D_00236528 < 0) {
                    D_00236528 = 5;
                }
            }
            if (D_00236528 == 0) {
                D_00236530 = 0;
                if (gFieldPad->pressed & 0x40) {
                    D_00236534--;
                }
                if (gFieldPad->pressed & 0x80) {
                    D_00236534++;
                }
                if (D_00236534 >= 3) {
                    D_00236534 = 0;
                }
                if (D_00236534 < 0) {
                    D_00236534 = 2;
                }
            }
        }
        do {
            if (D_00236534 == 0 && D_00236528 != 2) {
                break;
            }
            if (D_00236534 == 1 && D_00236528 != 2) {
                break;
            }
            if (D_00236534 == 2 && D_0023652C != 2) {
                break;
            }
            D_00236530 = 3;
            if (gFieldPad->held & 0x10000) {
                showStep++;
                if (gFieldPad->pressed & 0x40) {
                    D_002458D4 <<= 4;
                }
                if (gFieldPad->pressed & 0x80) {
                    D_002458D4 >>= 4;
                }
                if (D_002458D4 <= 0) {
                    D_002458D4 = 1;
                }
                if (D_002458D4 >= 0x1001) {
                    D_002458D4 = 0x1000;
                }
                if (gFieldPad->pressed & 0x10) {
                    D_002458D0 += D_002458D4;
                }
                if (gFieldPad->pressed & 0x20) {
                    D_002458D0 -= D_002458D4;
                }
                D_002458D0 = (u16) D_002458D0;
            } else {
                s32 moved = 0;
                if (gFieldPad->pressed & 0x80) {
                    moved = 1;
                    D_0023653C++;
                }
                if (gFieldPad->pressed & 0x40) {
                    moved++;
                    D_0023653C--;
                }
                if (moved) {
                    if (D_0023653C < 0) {
                        D_0023653C = 0;
                    }
                    D_002458D0 = FieldMapListGet(D_0023653C);
                    while (D_002458D0 == (-1)) {
                        D_0023653C--;
                        D_002458D0 = FieldMapListGet(D_00245890);
                    }
                }
            }
        } while (0);
        switch (D_00236534) {
        case 0:
            switch (D_00236528) {
            case 1:
                D_00236530 = 1;
                if (gFieldPad->held & 0x10000) {
                    showStep++;
                    if (gFieldPad->pressed & 0x40) {
                        D_002458D4 <<= 4;
                    }
                    if (gFieldPad->pressed & 0x80) {
                        D_002458D4 >>= 4;
                    }
                    if (D_002458D4 <= 0) {
                        D_002458D4 = 1;
                    }
                    if (D_002458D4 >= 0x1001) {
                        D_002458D4 = 0x1000;
                    }
                    if (gFieldPad->pressed & 0x10) {
                        D_00245894 += D_002458D4;
                    }
                    if (gFieldPad->pressed & 0x20) {
                        D_00245894 -= D_002458D4;
                    }
                    D_00245894 = (u16) D_00245894;
                } else {
                    D_00245890 = FieldMapListNearestIndex(D_00245894);
                    if (gFieldPad->pressed & 0x80) {
                        D_00245890++;
                    }
                    if (gFieldPad->pressed & 0x40) {
                        D_00245890--;
                    }
                    if (D_00245890 < 0) {
                        D_00245890 = 0;
                    }
                    if (FieldMapListGet(D_00245890) == (-1)) {
                        D_00245890--;
                    }
                    D_00245894 = FieldMapListGet(D_00245890);
                }
                break;
            case 3: {
                u8 *flag = gSaveTimeOfDayPtr;
                s32 value = *flag;
                D_00236530 = 4;
                if (gFieldPad->pressed & 0x80) {
                    value++;
                }
                if (gFieldPad->pressed & 0x40) {
                    value--;
                }
                if (value >= 4) {
                    value = 0;
                }
                if (value < 0) {
                    value = 3;
                }
                *flag = value;
                break;
            }
            default:
                if (D_00236528 < 0) {
                    D_00236528 = 3;
                }
                if (D_00236528 >= 4) {
                    D_00236528 = 0;
                }
                break;
            }
            break;
        case 1:
            if (D_00236528 == 1) {
                D_00236530 = 1;
                if (gFieldPad->held & 0x10000) {
                    showStep++;
                    if (gFieldPad->pressed & 0x40) {
                        D_00245894 -= 0x100;
                    }
                    if (gFieldPad->pressed & 0x80) {
                        D_00245894 += 0x100;
                    }
                    D_00245894 = (u16) D_00245894;
                } else {
                    D_00245890 = FieldMapListNearestIndex(D_00245894);
                    if (gFieldPad->pressed & 0x80) {
                        D_00245890++;
                    }
                    if (gFieldPad->pressed & 0x40) {
                        D_00245890--;
                    }
                    if (D_00245890 < 0) {
                        D_00245890 = 0;
                    }
                    if (FieldMapListGet(D_00245890) == (-1)) {
                        D_00245890--;
                    }
                    D_00245894 = FieldMapListGet(D_00245890);
                }
            } else {
                if (D_00236528 < 0) {
                    D_00236528 = 2;
                }
                if (D_00236528 >= 3) {
                    D_00236528 = 0;
                }
            }
            break;
        case 2:
            if (D_00236538 == (-1)) {
                D_00236528 = 0;
                if (gFieldPad->pressed & 0x20) {
                    D_00236528 = 1;
                    D_00236538 = 0;
                }
            } else {
                D_00236528 = 1;
                D_00236530 = 0x32;
                if (gFieldPad->pressed & 0x400) {
                    D_0023652C--;
                }
                if (gFieldPad->pressed & 0x10000) {
                    D_0023652C++;
                }
                if (D_0023652C < 0) {
                    D_0023652C = 0;
                }
                if (D_0023652C >= 3) {
                    D_0023652C = 2;
                }
                if (D_0023652C != 2) {
                    if (gFieldPad->pressed & 0x40) {
                        D_00236538--;
                    }
                    if (gFieldPad->pressed & 0x80) {
                        D_00236538++;
                    }
                    if (gFieldPad->pressed & 0x10) {
                        D_00236538 -= 8;
                    }
                    if (gFieldPad->pressed & 0x20) {
                        D_00236538 += 8;
                    }
                } else {
                    if (gFieldPad->pressed & 0x80) {
                        D_002458C0++;
                    }
                    if (gFieldPad->pressed & 0x40) {
                        D_002458C0--;
                    }
                    if (D_002458C0 < 0) {
                        D_002458C0 = 0;
                    }
                }
                if (D_00236538 < (-1)) {
                    D_00236538 = -1;
                } else {
                    switch (D_0023652C) {
                    case 0:
                        if (D_00236538 >= D_002458C8) {
                            D_00236538 = D_002458C8 - 1;
                        }
                        break;
                    case 1:
                        if (D_00236538 >= D_002458CC) {
                            D_00236538 = D_002458CC - 1;
                        }
                        break;
                    case 2:
                        break;
                    }
                }
            }
            break;
        }
    }
    do {
        if (gFieldPad->off & 0x200) {
            break;
        }
        if (!(gFieldPad->pressed & 2)) {
            break;
        }
        if (FieldGetState() == 1) {
            break;
        }
        if (FieldGetState() == 5) {
            break;
        }
        if (D_00236534 != 2) {
            FieldMapRequest(D_00245894, D_002458D0);
        } else {
            if (D_0023652C == 2) {
                FieldMapRequest(D_00245894, D_002458C0);
                D_0023652C = 0;
            }
        }
    } while (0);
    njPrint(0xA0002, STR_0023C750);
    njPrintC((D_00236530 + 5) | 0x10000, gDebugProgramCursorMark);
    njPrint(0x20004, STR_0023C760, gFieldMap);
    (*((s32(**)(s32, const char *, ...)) njPrintSlot))(0x20005, STR_0023C778, D_00236534);
    if (showStep) {
        s32 digits = 0;
        s32 rest = D_002458D4;
        s32 i;
        for (i = 0; i < 4; i++) {
            rest >>= 4;
            if (rest != 0) {
                digits++;
            }
        }
        if (D_00236528 == 1) {
            njPrintC(((0x12 - digits) << 16) | (D_00236530 + 4), STR_0023C788);
        } else {
            njPrintC(((0x15 - digits) << 16) | (D_00236530 + 4), STR_0023C788);
        }
    }
    switch (D_00236534) {
    case 0:
    case 1:
        njPrint(0x20006, STR_0023C790, D_00245894);
        break;
    case 2:
        switch (D_0023652C) {
        case 0: {
            s32 n = 0;
            s32 index = 0;
            s32 none;
            s32 last = 0;
            s32 found;
            D_002458C4 = 0;
            D_002458C8 = 0;
            none = -1;
            do {
                found = FieldMapListGet(index);
                if (found != none) {
                    s32 id = FieldMapListGet(index);
                    if ((last & 0xFF00) != (id & 0xFF00)) {
                        last = id;
                        if (n == D_00236538) {
                            njPrintColor(0xFFC00000);
                            D_002458C4 = id;
                        } else {
                            njPrintColor(0xFFC0C0C0);
                        }
                        njPrint(((((n % 8) * 5) + 2) << 16) | ((n / 8) + 7), STR_0023C7A8, id);
                        n++;
                        D_002458C8++;
                    }
                }
                index++;
            } while (found != none);
            njPrintColor(0xFFC0C0C0);
            break;
        }
        case 1: {
            s32 n = 0;
            s32 index = 0;
            s32 found;
            D_00245894 = 0;
            D_002458CC = 0;
            do {
                found = FieldMapListGet(index);
                if (found != (-1)) {
                    s32 id = FieldMapListGet(index);
                    if ((id & 0xFF00) == (D_002458C4 & 0xFF00)) {
                        if (n == D_00236538) {
                            njPrintColor(0xFFC00000);
                            D_00245894 = id;
                        } else {
                            njPrintColor(0xFFC0C0C0);
                        }
                        njPrint(((((n % 8) * 5) + 2) << 16) | ((n / 8) + 7), STR_0023C7A8, id);
                        n++;
                        D_002458CC++;
                    }
                }
                index++;
            } while (found != (-1));
            njPrintColor(0xFFC0C0C0);
            break;
        }
        case 2:
            if (D_0023652C == 2) {
                njPrint(0x20008, STR_0023C7B0, D_002458D0);
            }
            break;
        }
        break;
    }
    if (D_00236534 != 2) {
        s32 minutes;
        s32 seconds;
        static const char name0[] = STR_0023C7C8;
        static const char name1[] = STR_0023C7D0;
        static const char name2[] = STR_0023C7D8;
        static const char name3[] = STR_0023C7E0;
        njPrint(0x20008, STR_0023C7B0, D_002458D0);
        njPrint(0x20009, STR_0023C7E8, D_00236540[*gSaveTimeOfDayPtr]);
        njPrint(0x2000A, STR_0023C7F8, *fldModelTable);
        syMallocStat(&minutes, &seconds);
        njPrint(0x2000B, STR_0023C808, minutes);
        njPrint(0x2000C, STR_0023C820, seconds);
    }
    if (D_00239ED0 != 0) {
        njPrintC(0x1000D, NoteLogNameGet(D_00239ED0));
    }
}
