#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00112348;

typedef struct {
    u8 pad0[0x4];
    s32 unk4;
    u8 pad8[0x4];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x18];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    u8 pad9C[0x4];
    s32 unkA0;
    s32 unkA4;
    s32 unkA8;
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
    u8 padC4[0x4];
    f32 unkC8;
    s32 unkCC;
    s32 unkD0;
    s32 unkD4;
    s32 unkD8;
    s32 unkDC;
    s32 unkE0;
    u8 padE4[0x2C];
    s32 unk110;
    s32 unk114;
    u8 pad118[0x4];
    s32 unk11C;
    u8 pad120[0xC];
    s32 unk12C;
} Stats00112348;

typedef struct {
    s32 name;
} Sheet00112348;

typedef struct {
    u8 pad0[0x48];
    s32 count;              /* +0x48 */
    u8 pad4C[0x28];
    s32 unk74;
    u8 pad78[4];
    s32 unk7C;
    u8 pad80[0xA0];
    Sheet00112348 *sheet;   /* +0x120 */
    Stats00112348 stats;    /* +0x124 */
} Unit00112348;

extern Pad00112348 btlPads[];
extern Unit00112348 btlUnits[];
extern s32 btlDebugItem;
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern void DbgBtlPrintCursor(s32, s32);
extern s32 btlDebugColumn;
extern s32 dbgAiActionSet;
extern s32 dbgAiSkill;
extern char dbgCharParamPageUnk4Text[];
extern char dbgCharParamPageUnkCText[];
extern char dbgCharParamPageUnk10Text[];
extern char dbgCharParamPageUnk14Text[];
extern char dbgCharParamPageUnk18Text[];
extern char dbgCharParamPageUnk1CText[];
extern char dbgCharParamPageUnk20Text[];
extern char dbgCharParamPageUnk24Text[];
extern char dbgCharParamPageUnk28Text[];
extern char dbgCharParamPageUnk2CText[];
extern char dbgCharParamPageUnk30Text[];
extern char dbgCharParamPageUnk34Text[];
extern char dbgCharParamPageUnk38Text[];
extern char dbgCharParamPageUnk84Text[];
extern char dbgCharParamPageUnk88Text[];
extern char dbgCharParamPageUnk8CText[];
extern char dbgCharParamPageUnk90Text[];
extern char dbgCharParamPageUnk94Text[];
extern char dbgCharParamPageCursorMarkText[];
extern char dbgCharParamPageUnkC8Text[];
extern char dbgCharParamPageUnkCCText[];
extern char dbgCharParamPageUnkD0Text[];
extern char dbgCharParamPageUnk110Text[];
extern char dbgCharParamPageUnk114Text[];
extern char dbgCharParamPageUnk11CText[];
extern char dbgCharParamPageUnkD4Text[];
extern char dbgCharParamPageUnkD8Text[];
extern char dbgCharParamPageUnkDCText[];
extern char dbgCharParamPageLine1Text[];
extern char dbgCharParamPageLine2Text[];
extern char dbgCharParamPageUnkA0Text[];
extern char dbgCharParamPageUnkA4Text[];
extern char dbgCharParamPageUnkA8Text[];
extern char dbgCharParamPageUnkACText[];
extern char dbgCharParamPageUnkB0Text[];
extern char dbgCharParamPageUnkB4Text[];
extern char dbgCharParamPageUnkB8Text[];
extern char dbgCharParamPageUnkBCText[];
extern char dbgCharParamPageUnkC0Text[];
extern char dbgCharParamPageUnk54Text[];
extern char dbgCharParamPageUnk6CText[];
extern char dbgCharParamPageUnk58Text[];
extern char dbgCharParamPageUnk5CText[];
extern char dbgCharParamPageUnk60Text[];
extern char dbgCharParamPageUnk64Text[];
extern char dbgCharParamPageUnk68Text[];
extern char dbgCharParamPageUnk12CText[];
extern char dbgCharParamPageAiActionSetText[];
extern char dbgCharParamPageUnk7CText[];
extern char dbgCharParamPageAiSkillText[];
extern char dbgCharParamPageUnk74Text[];
extern char dbgCharParamPageDebugUnitText[];
extern char dbgCharParamPageDebugUnit2Text[];
extern char dbgCharParamPageDebugItemText[];

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)
#define BITS ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintBSlot)

/* Up and down move the cursor over LAST + 1 lines. */
#define CURSOR(last) \
    if (btlPads[1].pressed & 0x10) { \
        if (--btlDebugCursor < 0) { \
            btlDebugCursor = last; \
        } \
    } else if (btlPads[1].pressed & 0x20) { \
        if (++btlDebugCursor >= (last) + 1) { \
            btlDebugCursor = 0; \
        } \
    }
#define STEP() \
    step = 1.0f; \
    if (btlPads[1].held & 4) { \
        step = 10.0f; \
    } \
    if (btlPads[1].pressed & 0x40) { \
        step = -step; \
    }

/* The debug menu's pages for a unit's numbers. */
void DbgBtlCharParamPage(void) {
    Stats00112348 *stats;

    if (btlPads[1].pressed & 0x20000) {
        if (--btlDebugUnit < 0) {
            btlDebugUnit = 11;
        }
    }
    if (btlPads[1].pressed & 0x10000) {
        if (++btlDebugUnit >= 12) {
            btlDebugUnit = 0;
        }
    }
    stats = &btlUnits[btlDebugUnit].stats;
    if (btlDebugCursor == 0) {
        if (btlPads[1].pressed & 0x40) {
            if (--btlDebugItem < 0) {
                btlDebugItem = 2;
            }
            btlDebugCursor = 0;
        } else if (btlPads[1].pressed & 0x80) {
            if (++btlDebugItem >= 3) {
                btlDebugItem = 0;
            }
            btlDebugCursor = 0;
        }
    }
    switch (btlDebugItem) {
    case 0: {
        f32 step;

        CURSOR(18) else if (btlPads[1].pressed & 0xC0) {
            STEP()
            switch (btlDebugCursor) {
            case 1:
                stats->unk4 += (s32)step;
                break;
            case 2:
                stats->unkC += (s32)step * 10;
                break;
            case 3:
                stats->unk10 += (s32)step * 10;
                break;
            case 4:
                stats->unk14 += (s32)step * 10;
                break;
            case 5:
                stats->unk18 += (s32)step * 10;
                break;
            case 6:
                stats->unk1C += (s32)step * 10;
                break;
            case 7:
                stats->unk20 += (s32)step * 10;
                break;
            case 8:
                stats->unk24 += (s32)step;
                break;
            case 9:
                stats->unk28 += (s32)step;
                break;
            case 10:
                stats->unk2C += (s32)step;
                break;
            case 11:
                stats->unk30 += (s32)step;
                break;
            case 12:
                stats->unk34 += (s32)step;
                break;
            case 13:
                stats->unk38 += (s32)step;
                break;
            case 14:
                stats->unk84 += (s32)step;
                break;
            case 15:
                stats->unk88 += (s32)step;
                break;
            case 16:
                stats->unk8C += (s32)step;
                break;
            case 17:
                stats->unk90 += (s32)step;
                break;
            case 18:
                stats->unk94 += (s32)step;
                break;
            }
        }
        if (btlDebugCursor == 0) {
            DbgBtlPrintCursor(1, 9);
        } else if (btlDebugCursor < 10) {
            DbgBtlPrintCursor(1, btlDebugCursor + 10);
        } else {
            DbgBtlPrintCursor(0x15, btlDebugCursor + 1);
        }
        PRINT(0x3000B, dbgCharParamPageUnk4Text, stats->unk4);
        PRINT(0x3000C, dbgCharParamPageUnkCText, stats->unkC);
        PRINT(0x3000D, dbgCharParamPageUnk10Text, stats->unk10);
        PRINT(0x3000E, dbgCharParamPageUnk14Text, stats->unk14);
        PRINT(0x3000F, dbgCharParamPageUnk18Text, stats->unk18);
        PRINT(0x30010, dbgCharParamPageUnk1CText, stats->unk1C);
        PRINT(0x30011, dbgCharParamPageUnk20Text, stats->unk20);
        PRINT(0x30012, dbgCharParamPageUnk24Text, stats->unk24);
        PRINT(0x30013, dbgCharParamPageUnk28Text, stats->unk28);
        PRINT(0x17000B, dbgCharParamPageUnk2CText, stats->unk2C);
        PRINT(0x17000C, dbgCharParamPageUnk30Text, stats->unk30);
        PRINT(0x17000D, dbgCharParamPageUnk34Text, stats->unk34);
        PRINT(0x17000E, dbgCharParamPageUnk38Text, stats->unk38);
        PRINT(0x17000F, dbgCharParamPageUnk84Text, stats->unk84);
        PRINT(0x170010, dbgCharParamPageUnk88Text, stats->unk88);
        PRINT(0x170011, dbgCharParamPageUnk8CText, stats->unk8C);
        PRINT(0x170012, dbgCharParamPageUnk90Text, stats->unk90);
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170013, dbgCharParamPageUnk94Text, stats->unk94);
        break;
    }
    case 1: {
        f32 step;

        CURSOR(11) else if (btlPads[1].pressed & 0xC0) {
            STEP()
            switch (btlDebugCursor) {
            case 1:
                stats->unkC8 += step * 0.01f;
                break;
            case 2:
                stats->unkCC += (s32)step;
                break;
            case 3:
                stats->unkD0 += (s32)step;
                break;
            case 4:
                stats->unk110 += (s32)step;
                break;
            case 5:
                stats->unk114 += (s32)step;
                break;
            case 6:
                stats->unk11C += (s32)step;
                break;
            case 7:
                stats->unkD4 += (s32)step;
                break;
            case 8:
                stats->unkD8 += (s32)step;
                break;
            case 9:
                stats->unkDC += (s32)step;
                break;
            case 10:
            case 11:
                if (0.0f < step) {
                    if (--btlDebugColumn < 0) {
                        btlDebugColumn = 7;
                    }
                } else {
                    if (++btlDebugColumn >= 8) {
                        btlDebugColumn = 0;
                    }
                }
                break;
            }
        }
        if (btlPads[1].pressed & 4) {
            switch (btlDebugCursor) {
            case 10:
                stats->unk98 ^= 1 << btlDebugColumn;
                break;
            case 11:
                stats->unkE0 ^= 1 << btlDebugColumn;
                break;
            }
        }
        if (btlDebugCursor == 0) {
            DbgBtlPrintCursor(1, 9);
        } else if (btlDebugCursor < 10) {
            DbgBtlPrintCursor(1, btlDebugCursor + 10);
        } else if (btlDebugCursor == 10) {
            DbgBtlPrintCursor(0x15, 0xB);
            PRINT(((0x25 - btlDebugColumn) << 16) | 0xC, dbgCharParamPageCursorMarkText);
        } else if (btlDebugCursor == 11) {
            DbgBtlPrintCursor(0x15, 0xD);
            PRINT(((0x25 - btlDebugColumn) << 16) | 0xE, dbgCharParamPageCursorMarkText);
        }
        PRINT(0x3000B, dbgCharParamPageUnkC8Text, stats->unkC8);
        PRINT(0x3000C, dbgCharParamPageUnkCCText, stats->unkCC);
        PRINT(0x3000D, dbgCharParamPageUnkD0Text, stats->unkD0);
        PRINT(0x3000E, dbgCharParamPageUnk110Text, stats->unk110);
        PRINT(0x3000F, dbgCharParamPageUnk114Text, stats->unk114);
        PRINT(0x30010, dbgCharParamPageUnk11CText, stats->unk11C);
        PRINT(0x30011, dbgCharParamPageUnkD4Text, stats->unkD4);
        PRINT(0x30012, dbgCharParamPageUnkD8Text, stats->unkD8);
        PRINT(0x30013, dbgCharParamPageUnkDCText, stats->unkDC);
        PRINT(0x17000B, dbgCharParamPageLine1Text);
        ((void (*)(s32, s32, s32)) *(s32 *)njPrintBSlot)(0x1E000B, stats->unk98, 8);
        PRINT(0x17000D, dbgCharParamPageLine2Text);
        ((void (*)(s32, s32, s32)) *(s32 *)njPrintBSlot)(0x1E000D, stats->unkE0, 8);
        break;
    }
    case 2:
        if (btlDebugUnit < 4) {
            f32 step;

            CURSOR(21) else if (btlPads[1].pressed & 0xC0) {
                STEP()
                switch (btlDebugCursor) {
                case 1:
                    stats->unkA0 += (s32)step;
                    break;
                case 2:
                    stats->unkA4 += (s32)step;
                    break;
                case 3:
                    stats->unkA8 += (s32)step;
                    break;
                case 4:
                    stats->unkAC += (s32)step;
                    break;
                case 5:
                    stats->unkB0 += (s32)step;
                    break;
                case 6:
                    stats->unkB4 += (s32)step;
                    break;
                case 7:
                    stats->unkB8 += (s32)step;
                    break;
                case 8:
                    stats->unkBC += (s32)step;
                    break;
                case 9:
                    stats->unkC0 += (s32)step;
                    break;
                case 10:
                    stats->unk54 += (s32)step;
                    break;
                case 11:
                    stats->unk6C += (s32)step;
                    break;
                case 12:
                    stats->unk58 += (s32)step;
                    break;
                case 13:
                    stats->unk70 += (s32)step;
                    break;
                case 14:
                    stats->unk5C += (s32)step;
                    break;
                case 15:
                    stats->unk74 += (s32)step;
                    break;
                case 16:
                    stats->unk60 += (s32)step;
                    break;
                case 17:
                    stats->unk78 += (s32)step;
                    break;
                case 18:
                    stats->unk64 += (s32)step;
                    break;
                case 19:
                    stats->unk7C += (s32)step;
                    break;
                case 20:
                    stats->unk68 += (s32)step;
                    break;
                case 21:
                    stats->unk80 += (s32)step;
                    break;
                }
            }
            if (btlDebugCursor == 0) {
                DbgBtlPrintCursor(1, 9);
            } else if (btlDebugCursor < 10) {
                DbgBtlPrintCursor(1, btlDebugCursor + 10);
            } else {
                DbgBtlPrintCursor(0x15, btlDebugCursor + 1);
            }
            PRINT(0x3000B, dbgCharParamPageUnkA0Text, stats->unkA0);
            PRINT(0x3000C, dbgCharParamPageUnkA4Text, stats->unkA4);
            PRINT(0x3000D, dbgCharParamPageUnkA8Text, stats->unkA8);
            PRINT(0x3000E, dbgCharParamPageUnkACText, stats->unkAC);
            PRINT(0x3000F, dbgCharParamPageUnkB0Text, stats->unkB0);
            PRINT(0x30010, dbgCharParamPageUnkB4Text, stats->unkB4);
            PRINT(0x30011, dbgCharParamPageUnkB8Text, stats->unkB8);
            PRINT(0x30012, dbgCharParamPageUnkBCText, stats->unkBC);
            PRINT(0x30013, dbgCharParamPageUnkC0Text, stats->unkC0);
            PRINT(0x17000B, dbgCharParamPageUnk54Text, stats->unk54);
            PRINT(0x17000C, dbgCharParamPageUnk6CText, stats->unk6C);
            PRINT(0x17000D, dbgCharParamPageUnk58Text, stats->unk58);
            ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000E, dbgCharParamPageUnk6CText, stats->unk70);
            PRINT(0x17000F, dbgCharParamPageUnk5CText, stats->unk5C);
            ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170010, dbgCharParamPageUnk6CText, stats->unk74);
            PRINT(0x170011, dbgCharParamPageUnk60Text, stats->unk60);
            ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170012, dbgCharParamPageUnk6CText, stats->unk78);
            PRINT(0x170013, dbgCharParamPageUnk64Text, stats->unk64);
            ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170014, dbgCharParamPageUnk6CText, stats->unk7C);
            PRINT(0x170015, dbgCharParamPageUnk68Text, stats->unk68);
            ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170016, dbgCharParamPageUnk6CText, stats->unk80);
        } else {
            f32 step;

            CURSOR(3) else if (btlPads[1].pressed & 0xC0) {
                STEP()
                switch (btlDebugCursor) {
                case 1:
                    stats->unk12C += (s32)step;
                    break;
                case 2:
                    if (step < 0.0f) {
                        if (--dbgAiActionSet < 0) {
                            dbgAiActionSet = 4;
                        }
                    } else {
                        if (++dbgAiActionSet >= 5) {
                            dbgAiActionSet = 0;
                        }
                    }
                    break;
                case 3:
                    if (step < 0.0f) {
                        if (--dbgAiSkill < 0) {
                            dbgAiSkill = 5;
                        }
                    } else {
                        if (++dbgAiSkill >= 6) {
                            dbgAiSkill = 0;
                        }
                    }
                    break;
                }
            }
            if (btlDebugCursor == 0) {
                DbgBtlPrintCursor(1, 9);
            } else {
                DbgBtlPrintCursor(1, btlDebugCursor + 10);
            }
            PRINT(0x3000B, dbgCharParamPageUnk12CText, stats->unk12C);
            if (dbgAiActionSet < 4) {
                ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000C, dbgCharParamPageAiActionSetText, dbgAiActionSet, btlUnits[btlDebugUnit].unk7C);
            } else {
                ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000C, dbgCharParamPageUnk7CText, btlUnits[btlDebugUnit].unk7C);
            }
            if (dbgAiSkill < 5) {
                ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000D, dbgCharParamPageAiSkillText, dbgAiSkill, btlUnits[btlDebugUnit].unk74);
            } else {
                ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000D, dbgCharParamPageUnk74Text, btlUnits[btlDebugUnit].unk74);
            }
        }
        break;
    }
    if (btlUnits[btlDebugUnit].count > 0) {
        if (btlDebugUnit < 4) {
            PRINT(0x10008, dbgCharParamPageDebugUnitText, btlDebugUnit, btlUnits[btlDebugUnit].sheet->name);
        } else {
            PRINT(0x10008, dbgCharParamPageDebugUnitText, btlDebugUnit, btlUnits[btlDebugUnit].sheet->name);
        }
    } else {
        PRINT(0x10008, dbgCharParamPageDebugUnit2Text, btlDebugUnit);
    }
    PRINT(0x30009, dbgCharParamPageDebugItemText, btlDebugItem + 1);
}
