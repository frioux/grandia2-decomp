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
extern char D_00166C58[];
extern char D_00166C68[];
extern char D_00166C78[];
extern char D_00166C88[];
extern char D_00166C98[];
extern char D_00166CA8[];
extern char D_00166CB8[];
extern char D_00166CC8[];
extern char D_00166CD8[];
extern char D_00166CE8[];
extern char D_00166CF8[];
extern char D_00166D08[];
extern char D_00166D18[];
extern char D_00166D28[];
extern char D_00166D38[];
extern char D_00166D48[];
extern char D_00166D58[];
extern char D_00166D68[];
extern char D_00166D78[];
extern char D_00166D80[];
extern char D_00166D90[];
extern char D_00166DA0[];
extern char D_00166DB0[];
extern char D_00166DC0[];
extern char D_00166DD0[];
extern char D_00166DE0[];
extern char D_00166DF0[];
extern char D_00166E00[];
extern char D_00166E10[];
extern char D_00166E18[];
extern char D_00166E20[];
extern char D_00166E30[];
extern char D_00166E40[];
extern char D_00166E50[];
extern char D_00166E60[];
extern char D_00166E70[];
extern char D_00166E80[];
extern char D_00166E90[];
extern char D_00166EA0[];
extern char D_00166EB0[];
extern char D_00166EC0[];
extern char D_00166ED0[];
extern char D_00166EE0[];
extern char D_00166EF0[];
extern char D_00166F00[];
extern char D_00166F10[];
extern char D_00166F20[];
extern char D_00166F30[];
extern char D_00166F40[];
extern char D_00166F50[];
extern char D_00166F60[];
extern char D_00166F70[];
extern char D_00166F88[];
extern char D_00166FA0[];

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
        PRINT(0x3000B, D_00166C58, stats->unk4);
        PRINT(0x3000C, D_00166C68, stats->unkC);
        PRINT(0x3000D, D_00166C78, stats->unk10);
        PRINT(0x3000E, D_00166C88, stats->unk14);
        PRINT(0x3000F, D_00166C98, stats->unk18);
        PRINT(0x30010, D_00166CA8, stats->unk1C);
        PRINT(0x30011, D_00166CB8, stats->unk20);
        PRINT(0x30012, D_00166CC8, stats->unk24);
        PRINT(0x30013, D_00166CD8, stats->unk28);
        PRINT(0x17000B, D_00166CE8, stats->unk2C);
        PRINT(0x17000C, D_00166CF8, stats->unk30);
        PRINT(0x17000D, D_00166D08, stats->unk34);
        PRINT(0x17000E, D_00166D18, stats->unk38);
        PRINT(0x17000F, D_00166D28, stats->unk84);
        PRINT(0x170010, D_00166D38, stats->unk88);
        PRINT(0x170011, D_00166D48, stats->unk8C);
        PRINT(0x170012, D_00166D58, stats->unk90);
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170013, D_00166D68, stats->unk94);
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
            PRINT(((0x25 - btlDebugColumn) << 16) | 0xC, D_00166D78);
        } else if (btlDebugCursor == 11) {
            DbgBtlPrintCursor(0x15, 0xD);
            PRINT(((0x25 - btlDebugColumn) << 16) | 0xE, D_00166D78);
        }
        PRINT(0x3000B, D_00166D80, stats->unkC8);
        PRINT(0x3000C, D_00166D90, stats->unkCC);
        PRINT(0x3000D, D_00166DA0, stats->unkD0);
        PRINT(0x3000E, D_00166DB0, stats->unk110);
        PRINT(0x3000F, D_00166DC0, stats->unk114);
        PRINT(0x30010, D_00166DD0, stats->unk11C);
        PRINT(0x30011, D_00166DE0, stats->unkD4);
        PRINT(0x30012, D_00166DF0, stats->unkD8);
        PRINT(0x30013, D_00166E00, stats->unkDC);
        PRINT(0x17000B, D_00166E10);
        ((void (*)(s32, s32, s32)) *(s32 *)njPrintBSlot)(0x1E000B, stats->unk98, 8);
        PRINT(0x17000D, D_00166E18);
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
            PRINT(0x3000B, D_00166E20, stats->unkA0);
            PRINT(0x3000C, D_00166E30, stats->unkA4);
            PRINT(0x3000D, D_00166E40, stats->unkA8);
            PRINT(0x3000E, D_00166E50, stats->unkAC);
            PRINT(0x3000F, D_00166E60, stats->unkB0);
            PRINT(0x30010, D_00166E70, stats->unkB4);
            PRINT(0x30011, D_00166E80, stats->unkB8);
            PRINT(0x30012, D_00166E90, stats->unkBC);
            PRINT(0x30013, D_00166EA0, stats->unkC0);
            PRINT(0x17000B, D_00166EB0, stats->unk54);
            PRINT(0x17000C, D_00166EC0, stats->unk6C);
            PRINT(0x17000D, D_00166ED0, stats->unk58);
            ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000E, D_00166EC0, stats->unk70);
            PRINT(0x17000F, D_00166EE0, stats->unk5C);
            ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170010, D_00166EC0, stats->unk74);
            PRINT(0x170011, D_00166EF0, stats->unk60);
            ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170012, D_00166EC0, stats->unk78);
            PRINT(0x170013, D_00166F00, stats->unk64);
            ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170014, D_00166EC0, stats->unk7C);
            PRINT(0x170015, D_00166F10, stats->unk68);
            ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170016, D_00166EC0, stats->unk80);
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
            PRINT(0x3000B, D_00166F20, stats->unk12C);
            if (dbgAiActionSet < 4) {
                ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000C, D_00166F30, dbgAiActionSet, btlUnits[btlDebugUnit].unk7C);
            } else {
                ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000C, D_00166F40, btlUnits[btlDebugUnit].unk7C);
            }
            if (dbgAiSkill < 5) {
                ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000D, D_00166F50, dbgAiSkill, btlUnits[btlDebugUnit].unk74);
            } else {
                ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000D, D_00166F60, btlUnits[btlDebugUnit].unk74);
            }
        }
        break;
    }
    if (btlUnits[btlDebugUnit].count > 0) {
        if (btlDebugUnit < 4) {
            PRINT(0x10008, D_00166F70, btlDebugUnit, btlUnits[btlDebugUnit].sheet->name);
        } else {
            PRINT(0x10008, D_00166F70, btlDebugUnit, btlUnits[btlDebugUnit].sheet->name);
        }
    } else {
        PRINT(0x10008, D_00166F88, btlDebugUnit);
    }
    PRINT(0x30009, D_00166FA0, btlDebugItem + 1);
}
