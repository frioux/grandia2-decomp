#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad001136B0;

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 unk2A;
    s8 unk2B;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s8 unk32;
    s8 unk33;
    s8 flags;               /* +0x34 */
    s8 unk35;
    u8 pad36[4];
    u8 unk3A;
    u8 pad3B;
} Attack001136B0;

typedef struct {
    s32 name;
    u8 pad4[0xD8];
    Attack001136B0 attacks[1];  /* +0xDC */
} Sheet001136B0;

typedef struct {
    u8 pad0[0x48];
    s32 count;              /* +0x48 */
    u8 pad4C[0xD4];
    Sheet001136B0 *sheet;   /* +0x120 */
    u8 pad124[0x130];
} Unit001136B0;

extern Pad001136B0 btlPads[];
extern Unit001136B0 btlUnits[];
extern s32 btlDebugItem;
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern s32 btlDebugColumn;
extern char dbgCharParamPageCursorMarkText[];
extern char dbgParTestPageUnk18Text[];
extern char dbgParTestPageUnk1AText[];
extern char dbgParTestPageUnk1CText[];
extern char dbgParTestPageUnk20Text[];
extern char dbgParTestPageUnk22Text[];
extern char dbgParTestPageUnk24Text[];
extern char dbgParTestPageUnk26Text[];
extern char dbgParTestPageUnk28Text[];
extern char dbgParTestPageUnk2BText[];
extern char dbgParTestPageUnk2CText[];
extern char dbgParTestPageUnk2EText[];
extern char dbgParTestPageUnk30Text[];
extern char dbgParTestPageUnk32Text[];
extern char dbgParTestPageUnk33Text[];
extern char dbgParTestPageUnk3AText[];
extern char dbgParTestPageUnk35Text[];
extern char dbgParTestPageLine1Text[];
extern char dbgParTestPageDebugUnitText[];
extern char dbgParTestPageDebugUnit2Text[];
extern char dbgParTestPageDebugItemText[];
extern void DbgBtlPrintCursor(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)

/* The debug menu's page for a unit's attacks. */
void DbgBtlParTestPage(void) {
    Attack001136B0 *attack;
    f32 step;
    Unit001136B0 *unit;

    if (btlPads[1].pressed & 0x20000) {
        if (--btlDebugUnit < 0) {
            btlDebugUnit = 7;
        }
    }
    if (btlPads[1].pressed & 0x10000) {
        if (++btlDebugUnit >= 8) {
            btlDebugUnit = 0;
        }
    }
    if (btlDebugCursor == 0) {
        if (btlPads[1].pressed & 0x40) {
            if (--btlDebugItem < 0) {
                btlDebugItem = 4;
            }
            btlDebugCursor = 0;
        } else if (btlPads[1].pressed & 0x80) {
            if (++btlDebugItem >= 5) {
                btlDebugItem = 0;
            }
            btlDebugCursor = 0;
        }
    }
    attack = &btlUnits[btlDebugUnit + 4].sheet->attacks[btlDebugItem];
    if (btlPads[1].pressed & 0x10) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 17;
        }
    } else if (btlPads[1].pressed & 0x20) {
        if (++btlDebugCursor >= 18) {
            btlDebugCursor = 0;
        }
    } else if (btlPads[1].pressed & 0xC0) {
        step = 1.0f;
        if (btlPads[1].held & 4) {
            step = 10.0f;
        }
        if (btlPads[1].pressed & 0x40) {
            step = -step;
        }
        switch (btlDebugCursor) {
        case 1:
            attack->unk18 += (s32)step;
            break;
        case 2:
            attack->unk1A += (s32)step;
            break;
        case 3:
            attack->unk1C += (s32)step;
            break;
        case 4:
            attack->unk20 += (s32)step;
            break;
        case 5:
            attack->unk22 += (s32)step;
            break;
        case 6:
            attack->unk24 += (s32)step;
            break;
        case 7:
            attack->unk26 += (s32)step;
            break;
        case 8:
            attack->unk28 += (s32)step;
            break;
        case 9:
            attack->unk2B += (s32)step;
            break;
        case 10:
            attack->unk2C += (s32)step;
            break;
        case 11:
            attack->unk2E += (s32)step;
            break;
        case 12:
            attack->unk30 += (s32)step;
            break;
        case 13:
            attack->unk32 += (s32)step;
            break;
        case 14:
            attack->unk33 += (s32)step;
            break;
        case 15:
            attack->unk3A += (s32)step;
            break;
        case 16:
            attack->unk35 += (s32)step;
            break;
        case 17:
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
    if ((btlPads[1].pressed & 4) && btlDebugCursor == 17) {
        attack->flags ^= 1 << btlDebugColumn;
    }
    if (btlDebugCursor == 0) {
        DbgBtlPrintCursor(1, 9);
    } else if (btlDebugCursor < 10) {
        DbgBtlPrintCursor(1, btlDebugCursor + 10);
    } else if (btlDebugCursor == 17) {
        DbgBtlPrintCursor(0x15, 0x12);
        PRINT(((0x25 - btlDebugColumn) << 16) | 0x13, dbgCharParamPageCursorMarkText);
    } else {
        DbgBtlPrintCursor(0x15, btlDebugCursor + 1);
    }
    PRINT(0x3000B, dbgParTestPageUnk18Text, attack->unk18);
    PRINT(0x3000C, dbgParTestPageUnk1AText, attack->unk1A);
    PRINT(0x3000D, dbgParTestPageUnk1CText, attack->unk1C);
    PRINT(0x3000E, dbgParTestPageUnk20Text, attack->unk20);
    PRINT(0x3000F, dbgParTestPageUnk22Text, attack->unk22);
    PRINT(0x30010, dbgParTestPageUnk24Text, attack->unk24);
    PRINT(0x30011, dbgParTestPageUnk26Text, attack->unk26);
    PRINT(0x30012, dbgParTestPageUnk28Text, attack->unk28);
    PRINT(0x30013, dbgParTestPageUnk2BText, attack->unk2B);
    PRINT(0x17000B, dbgParTestPageUnk2CText, attack->unk2C);
    PRINT(0x17000C, dbgParTestPageUnk2EText, attack->unk2E);
    PRINT(0x17000D, dbgParTestPageUnk30Text, attack->unk30);
    PRINT(0x17000E, dbgParTestPageUnk32Text, attack->unk32);
    PRINT(0x17000F, dbgParTestPageUnk33Text, attack->unk33);
    PRINT(0x170010, dbgParTestPageUnk3AText, attack->unk3A);
    PRINT(0x170011, dbgParTestPageUnk35Text, attack->unk35);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170012, dbgParTestPageLine1Text);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintBSlot)(0x1E0012, attack->flags, 8);
    if (btlUnits[btlDebugUnit + 4].count > 0) {
        ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x10008, dbgParTestPageDebugUnitText, btlDebugUnit + 4, btlUnits[btlDebugUnit + 4].sheet->name);
    } else {
        ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x10008, dbgParTestPageDebugUnit2Text, btlDebugUnit + 4);
    }
    PRINT(0x30009, dbgParTestPageDebugItemText, btlDebugItem + 1);
}
