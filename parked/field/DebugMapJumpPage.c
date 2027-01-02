/* PARKED: DebugMapJumpPage at score 555 (3340 bytes, disc 3340, .rodata matches).
 * DebugPerformancePage and DebugProgramCallPage, above it, score 0: the three are
 * one original file (the cursor mark STR_0023C508 is a literal the performance
 * page emits and the other two reuse). In one file the literals' numbering is
 * right without NUMBER_STRINGS (the function alone scored 710).
 *
 * What is left in DebugMapJumpPage: which register reload takes for some spilled
 * `lui`s (v0/v1/a0/a2), one -1 in the first list (`n / 8` should share s4, the
 * loop's) and the operand registers of the second list's id compare.
 *
 * Ruled out here: plain njPrint for the D_00236534 print (1120), -1 for `none`
 * (1205), `while (found != -1)` alone (1085), without `#pragma oldas` (1055),
 * NUMBER_STRINGS 0-700, swapping the compare's operands (565), structs for the
 * variables. Reload's spill registers are v0/v1/a2; the disc also uses a0, which
 * with -1 in place of `none` would explain the head of the function. */
#pragma oldas
#include "common.h"
#include "field_debug.h"
#include "slots.h"

#define POLYGON_LISTS 5 /* opaque, opaque modifier, translucent, translucent modifier, punch-through */
#define sysGetPerfStats (*(void (**)(PerfStats *))sysPerfStatsGetSlot)
#define gsTextureMemory (*(u32 (**)(s32))njCalcTextureSlot) /* 0: free, 1: largest free block, 2: all */
#define PERF_LINES 4
#define PERF_CORNERS 9

typedef struct {
    s32 nativeSize;
    s32 nativeUsed;
    s32 nativePeak;
    s32 listSize[POLYGON_LISTS];
    s32 listUsed[POLYGON_LISTS];
    s32 taTime; /* ms */
    s32 renderTime;
} PerfStats;

extern PerfStats gPerfStats;
extern s32 gPerfCorner;
extern s8 gPerfShow;
extern s8 gFixed30Fps;
extern s32 gLibVersion;
extern s32 gDrawVertices;
extern s32 gDrawPolygons;
extern s32 gDrawObjects;
extern s32 gDrawParts;
extern s32 sPerfCursor;
extern s32 sPerfCursorLine;
extern char *gDebugOffOn[];
extern char *gDebugCornerNames[];

char *FieldMapVersionString(void);
void ProfileSetOn(s32 on);
s32 ProfileIsOn(void);

/* The PERFORMANCE page: versions, switches, what was drawn and memory use. */
void DebugPerformancePage(void) {
    s32 memTotal;
    s32 memBlock;
    u32 texFree;
    u32 texTotal;
    u32 texBlock;
    u32 pressed;
    s32 on;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            sPerfCursor--;
        }
        pressed = gFieldPad->pressed;
        if (pressed & PAD_DOWN) {
            sPerfCursor++;
        }
        if (sPerfCursor >= PERF_LINES) {
            sPerfCursor = 0;
        }
        if (sPerfCursor < 0) {
            sPerfCursor = PERF_LINES - 1;
        }
        switch (sPerfCursor) {
        case 0:
            sPerfCursorLine = 0;
            if (pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gPerfShow == 1) {
                    gPerfShow = 0;
                } else {
                    gPerfShow = 1;
                }
            }
            break;
        case 1:
            sPerfCursorLine = 1;
            if (pressed & PAD_LEFT) {
                gPerfCorner--;
            }
            if (pressed & PAD_RIGHT) {
                gPerfCorner++;
            }
            if (gPerfCorner >= PERF_CORNERS) {
                gPerfCorner = 0;
            }
            if (gPerfCorner < 0) {
                gPerfCorner = PERF_CORNERS - 1;
            }
            break;
        case 2:
            sPerfCursorLine = 2;
            if (pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gFixed30Fps == 1) {
                    gFixed30Fps = 0;
                } else {
                    gFixed30Fps = 1;
                }
            }
            break;
        case 3:
            sPerfCursorLine = 3;
            if (pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (ProfileIsOn() != 0) {
                    ProfileSetOn(0);
                } else {
                    ProfileSetOn(1);
                }
            }
            break;
        default:
            sPerfCursorLine = 0;
            break;
        }
    }
    sysGetPerfStats(&gPerfStats);
    DebugPrintf(0xA0002, STR_0023C480);
    DebugPrintf(0x1A0003, STR_0023C490, STR_0023C4A0);
    DebugPrintf(0x1A0004, STR_0023C4A8, gLibVersion);
    DebugPrintf(0x1A0005, STR_0023C4B8, STR_0023C4C8);
    DebugPrintf(0x1A0006, STR_0023C4D8, STR_0023C4E8);
    DebugPrintf(0x1A0007, STR_0023C4F8, FieldMapVersionString());
    DebugPuts((sPerfCursorLine + 4) | 0x10000, STR_0023C508);
    on = gPerfShow & 1;
    DebugPrintf(0x20004, STR_0023C510, gDebugOffOn[on]);
    DebugPuts(0x20005, STR_0023C520);
    DebugPuts(0xA0005, gDebugCornerNames[gPerfCorner]);
    on = gFixed30Fps & 1;
    DebugPrintf(0x20006, STR_0023C530, gDebugOffOn[on]);
    on = ProfileIsOn() & 1;
    DebugPrintf(0x20007, STR_0023C548, gDebugOffOn[on]);
    DebugPrintf(0x20008, STR_0023C560);
    DebugPrintf(0x20009, STR_0023C570, gDrawObjects);
    DebugPrintf(0x2000A, STR_0023C580, gDrawParts);
    DebugPrintf(0x2000B, STR_0023C590, gDrawVertices);
    DebugPrintf(0x2000C, STR_0023C5A8, gDrawPolygons);
    gDrawVertices = 0;
    gDrawPolygons = 0;
    gDrawParts = 0;
    gDrawObjects = 0;
    syMallocStat(&memTotal, &memBlock);
    DebugPuts(0x180009, STR_0023C5C0);
    DebugPrintf(0x18000A, STR_0023C5D0, memTotal);
    DebugPrintf(0x18000B, STR_0023C5E0, memBlock);
    texFree = gsTextureMemory(0);
    texTotal = gsTextureMemory(2);
    texBlock = gsTextureMemory(1);
    DebugPuts(0x18000D, STR_0023C5F0);
    DebugPrintf(0x18000E, STR_0023C600, texFree, texTotal);
    DebugPrintf(0x18000F, STR_0023C618, texBlock);
    DebugPrintf(0x180010, STR_0023C630, (f32)texFree / (f32)texTotal * 100.0f);
    DebugPuts(0x180011, STR_0023C640);
    DebugPrintf(0x180012, STR_0023C648, gPerfStats.taTime);
    DebugPrintf(0x180013, STR_0023C658, gPerfStats.renderTime);
    DebugPuts(0x2000D, STR_0023C668);
    DebugPrintf(0x2000E, STR_0023C678, gPerfStats.nativeUsed, gPerfStats.nativeSize);
    DebugPrintf(0x2000F, STR_0023C690, gPerfStats.nativePeak);
    DebugPuts(0x20011, STR_0023C6A0);
    DebugPrintf(0x20012, STR_0023C6B8, gPerfStats.listUsed[0], gPerfStats.listSize[0]);
    DebugPrintf(0x20013, STR_0023C6C8, gPerfStats.listUsed[1], gPerfStats.listSize[1]);
    DebugPrintf(0x20014, STR_0023C6D8, gPerfStats.listUsed[2], gPerfStats.listSize[2]);
    DebugPrintf(0x20015, STR_0023C6E8, gPerfStats.listUsed[3], gPerfStats.listSize[3]);
    DebugPrintf(0x20016, STR_0023C6F8, gPerfStats.listUsed[4], gPerfStats.listSize[4]);
}

extern s32 gDebugProgramCursor;
extern char *gDebugProgramNames[];
extern s32 gDebugProgramIndex;
extern s32 gDebugProgramArg;

extern void FieldCallProgram(s32);

/* the text of gDebugProgramNames, which the original file defines here */
static const char programName0[] = STR_0023C708;
static const char programName1[] = STR_0023C710;

void DebugProgramCallPage(void) {
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugProgramCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugProgramCursor += 1;
        }
        if (gDebugProgramCursor >= 2) {
            gDebugProgramCursor = 0;
        }
        if (gDebugProgramCursor < 0) {
            gDebugProgramCursor = 1;
        }
        switch (gDebugProgramCursor) {
        case 0:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugProgramIndex -= 1;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugProgramIndex += 1;
            }
            if (gDebugProgramIndex > 0) {
                gDebugProgramIndex = 0;
            }
            if (gDebugProgramIndex < 0) {
                gDebugProgramIndex = 0;
            }
            if (gFieldPad->pressed & PAD_B) {
                if (gDebugProgramIndex == 0) {
                    FieldCallProgram(gDebugProgramArg);
                }
            }
            break;
        case 1:
            if (gDebugProgramIndex == 0) {
                if (gFieldPad->pressed & PAD_LEFT) {
                    gDebugProgramArg -= 1;
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    gDebugProgramArg += 1;
                }
            }
            break;
        }
    }
    njPrintC(0xA0002, STR_0023C718);
    njPrintC((gDebugProgramCursor + 4) | 0x10000, STR_0023C508);
    njPrint(0x20004, STR_0023C728, gDebugProgramNames[gDebugProgramIndex]);
    if (gDebugProgramIndex == 0) {
        njPrint(0x20005, STR_0023C740, gDebugProgramArg);
    }
}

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
    njPrintC((D_00236530 + 5) | 0x10000, STR_0023C508);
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
