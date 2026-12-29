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
extern char D_00166D78[];
extern char D_00167088[];
extern char D_00167098[];
extern char D_001670A8[];
extern char D_001670B8[];
extern char D_001670C8[];
extern char D_001670D8[];
extern char D_001670E8[];
extern char D_001670F8[];
extern char D_00167108[];
extern char D_00167118[];
extern char D_00167128[];
extern char D_00167138[];
extern char D_00167148[];
extern char D_00167158[];
extern char D_00167168[];
extern char D_00167178[];
extern char D_00167188[];
extern char D_00167190[];
extern char D_001671A8[];
extern char D_001671C0[];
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
        PRINT(((0x25 - btlDebugColumn) << 16) | 0x13, D_00166D78);
    } else {
        DbgBtlPrintCursor(0x15, btlDebugCursor + 1);
    }
    PRINT(0x3000B, D_00167088, attack->unk18);
    PRINT(0x3000C, D_00167098, attack->unk1A);
    PRINT(0x3000D, D_001670A8, attack->unk1C);
    PRINT(0x3000E, D_001670B8, attack->unk20);
    PRINT(0x3000F, D_001670C8, attack->unk22);
    PRINT(0x30010, D_001670D8, attack->unk24);
    PRINT(0x30011, D_001670E8, attack->unk26);
    PRINT(0x30012, D_001670F8, attack->unk28);
    PRINT(0x30013, D_00167108, attack->unk2B);
    PRINT(0x17000B, D_00167118, attack->unk2C);
    PRINT(0x17000C, D_00167128, attack->unk2E);
    PRINT(0x17000D, D_00167138, attack->unk30);
    PRINT(0x17000E, D_00167148, attack->unk32);
    PRINT(0x17000F, D_00167158, attack->unk33);
    PRINT(0x170010, D_00167168, attack->unk3A);
    PRINT(0x170011, D_00167178, attack->unk35);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170012, D_00167188);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintBSlot)(0x1E0012, attack->flags, 8);
    if (btlUnits[btlDebugUnit + 4].count > 0) {
        ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x10008, D_00167190, btlDebugUnit + 4, btlUnits[btlDebugUnit + 4].sheet->name);
    } else {
        ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x10008, D_001671A8, btlDebugUnit + 4);
    }
    PRINT(0x30009, D_001671C0, btlDebugItem + 1);
}
