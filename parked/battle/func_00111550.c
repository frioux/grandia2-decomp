/* Parked: score 677. The high half of btlStartAdvantage is kept in two registers, which makes the frame 16 bytes bigger. */
#include "common.h"

typedef struct  {
    s32 count;
    s32 kind;
    s32 pace;
} Setup00111550;
extern s32 btlDebugCursor;
extern u32 btlDebugPadPressed;
extern Setup00111550 btlStageSetup;

typedef struct  {
    s32 mode;
    s32 unk4;
    u8 enemies[4];
    u8 allies[8];
} Test00111550;
extern Test00111550 btlStartAdvantage;
extern u8 btlSetupEnemies[];
extern u8 btlSetupParty[];
extern s32 btlEnemyAltSet;
extern char *D_001657F8[];
extern char *D_00165820[];
extern char D_00166A68[];
extern char D_00166A78[];
extern char D_00166A90[];
extern char D_00166A98[];
extern char D_00166AA8[];
extern char D_00166AB8[];
extern char D_00166AC8[];
extern char D_00166AD0[];
extern char D_00166AE0[];
extern char D_00166AE8[];
extern void DbgBtlPrintCursor(s32, s32);

s32 DebugEncountPage(void) {
    u8 *value;
    s32 i;
    value = (btlDebugCursor < 8) ? (&btlSetupEnemies[btlDebugCursor]) : (((u8 *) (&btlStartAdvantage)) + btlDebugCursor);
    if (btlDebugPadPressed & 0x10) {
        if ((--btlDebugCursor) < 0) {
            btlDebugCursor = 15;
        }
    } else
        if (btlDebugPadPressed & 0x20) {
        if ((++btlDebugCursor) >= 16) {
            btlDebugCursor = 0;
        }
    } else
        if (btlDebugPadPressed & 0x40) {
        if (btlDebugCursor < 8) {
            do {
                if ((*value) == 0) {
                    *value = 0xC2;
                } else {
                    *value -= 1;
                }
            }
            while (D_00165820[*value] == 0);
        } else
            if (btlDebugCursor < 12) {
            do {
                if ((*value) == 0) {
                    *value = 9;
                } else {
                    *value -= 1;
                }
            }
            while (D_001657F8[*value] == 0);
        } else
            if (btlDebugCursor == 12) {
            if (btlStageSetup.pace <= 0) {
                btlStageSetup.pace = 2;
            } else {
                do {
                }
                while (0);
                btlStageSetup.pace -= 1;
            }
        } else
            if (btlDebugCursor == 13) {
            if (btlStageSetup.count < 2) {
                btlStageSetup.count = 0x7F;
            } else {
                btlStageSetup.count -= 1;
            }
        } else
            if (btlDebugCursor == 14) {
            if (btlStageSetup.kind <= 0) {
                btlStageSetup.kind = 7;
            } else {
                btlStageSetup.kind -= 1;
            }
        } else {
            btlEnemyAltSet ^= 1;
        }
    } else
        if (btlDebugPadPressed & 0x80) {
        if (btlDebugCursor < 8) {
            do {
                if ((*value) == 0xC2) {
                    *value = 0;
                } else {
                    *value += 1;
                }
            }
            while (D_00165820[*value] == 0);
        } else
            if (btlDebugCursor < 12) {
            do {
                if ((*value) == 9) {
                    *value = 0;
                } else {
                    *value += 1;
                }
            }
            while (D_001657F8[*value] == 0);
        } else
            if (btlDebugCursor == 12) {
            if (btlStageSetup.pace >= 2) {
                btlStageSetup.pace = 0;
            } else {
                btlStageSetup.pace += 1;
            }
        } else
            if (btlDebugCursor == 13) {
            if (btlStageSetup.count >= 0x80) {
                btlStageSetup.count = 1;
            } else {
                btlStageSetup.count += 1;
            }
        } else
            if (btlDebugCursor == 14) {
            if (btlStageSetup.kind >= 7) {
                btlStageSetup.kind = 0;
            } else {
                btlStageSetup.kind += 1;
            }
        } else {
            btlEnemyAltSet ^= 1;
        }
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x10007, D_00166A68);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30009, D_00166A78);
    if (btlDebugCursor < 8) {
        DbgBtlPrintCursor(1, btlDebugCursor + 10);
    } else
        if (btlDebugCursor < 12) {
        DbgBtlPrintCursor(13, btlDebugCursor + 2);
    } else
        if (btlDebugCursor == 12) {
        DbgBtlPrintCursor(13, 15);
    } else {
        DbgBtlPrintCursor(13, btlDebugCursor + 4);
    }
    value = btlSetupEnemies;
    for (i = 0; i < 8; i++) {
        ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((i + 10) | 0x30000, D_00166A90, i, D_00165820[*(value++)]);
    }
    value = btlSetupEnemies - 4;
    for (i = 0; i < 4; i++) {
        ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((i + 10) | 0xF0000, D_00166A90, i, D_001657F8[*(value++)]);
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0xF000F, D_00166A98);
    switch (btlStartAdvantage.mode) {
        case 0:
            ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x100010, D_00166AA8);
            break;
        case 1:
            ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x100010, D_00166AB8);
            break;
        case 2:
            ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x100010, D_00166AC8);
            break;
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0xF0011, D_00166AD0, btlStageSetup.count);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0xF0012, D_00166AE0, btlStageSetup.kind);
    return ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0xF0013, D_00166AE8, btlEnemyAltSet);
}
