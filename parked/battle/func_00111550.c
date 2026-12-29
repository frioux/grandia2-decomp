/* Parked: score 250. Only the order of the registers of the strings: it follows the number of literals before the function in its original file (0 with the two to five of a file it would share). */
#include "common.h"
#include "slots.h"

typedef struct {
    s32 count;                  /* +0x0 */
    s32 kind;                   /* +0x4 */
    s32 pace;                   /* +0x8 */
    s32 unkC;                   /* +0xC */
    u8 party[4];                /* +0x10 */
    u8 enemies[8];              /* +0x14 */
} Setup00111550;

extern s32 btlDebugCursor;
extern u32 btlDebugPadPressed;
extern Setup00111550 btlStageSetup;
extern s32 D_001656E0;
extern char *D_001657F8[];
extern char *D_00165820[];
extern void DbgBtlPrintCursor(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...))*(s32 *)njPrintSlot)
#define VPRINT ((void (*)(s32, const char *, ...))*(s32 *)njPrintSlot)

s32 DebugEncountPage(void) {
    u8 *value;
    s32 i;
    value = btlDebugCursor < 8 ? &btlStageSetup.enemies[btlDebugCursor] : &btlStageSetup.party[btlDebugCursor - 8];
    if (btlDebugPadPressed & 0x10) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 15;
        }
    } else if (btlDebugPadPressed & 0x20) {
        if (++btlDebugCursor >= 16) {
            btlDebugCursor = 0;
        }
    } else if (btlDebugPadPressed & 0x40) {
        if (btlDebugCursor < 8) {
            do {
                if (*value == 0) {
                    *value = 0xC2;
                } else {
                    *value -= 1;
                }
            } while (D_00165820[*value] == 0);
        } else if (btlDebugCursor < 12) {
            do {
                if (*value == 0) {
                    *value = 9;
                } else {
                    *value -= 1;
                }
            } while (D_001657F8[*value] == 0);
        } else if (btlDebugCursor == 12) {
            if (btlStageSetup.pace <= 0) {
                btlStageSetup.pace = 2;
            } else {
                btlStageSetup.pace -= 1;
            }
        } else if (btlDebugCursor == 13) {
            if (btlStageSetup.count < 2) {
                btlStageSetup.count = 0x7F;
            } else {
                btlStageSetup.count -= 1;
            }
        } else if (btlDebugCursor == 14) {
            if (btlStageSetup.kind <= 0) {
                btlStageSetup.kind = 7;
            } else {
                btlStageSetup.kind -= 1;
            }
        } else {
            D_001656E0 ^= 1;
        }
    } else if (btlDebugPadPressed & 0x80) {
        if (btlDebugCursor < 8) {
            do {
                if (*value == 0xC2) {
                    *value = 0;
                } else {
                    *value += 1;
                }
            } while (D_00165820[*value] == 0);
        } else if (btlDebugCursor < 12) {
            do {
                if (*value == 9) {
                    *value = 0;
                } else {
                    *value += 1;
                }
            } while (D_001657F8[*value] == 0);
        } else if (btlDebugCursor == 12) {
            if (btlStageSetup.pace >= 2) {
                btlStageSetup.pace = 0;
            } else {
                btlStageSetup.pace += 1;
            }
        } else if (btlDebugCursor == 13) {
            if (btlStageSetup.count >= 0x80) {
                btlStageSetup.count = 1;
            } else {
                btlStageSetup.count += 1;
            }
        } else if (btlDebugCursor == 14) {
            if (btlStageSetup.kind >= 7) {
                btlStageSetup.kind = 0;
            } else {
                btlStageSetup.kind += 1;
            }
        } else {
            D_001656E0 ^= 1;
        }
    }
    PRINT(0x10007, STR_00166A68);
    VPRINT(0x30009, STR_00166A78);
    if (btlDebugCursor < 8) {
        DbgBtlPrintCursor(1, btlDebugCursor + 10);
    } else if (btlDebugCursor < 12) {
        DbgBtlPrintCursor(13, btlDebugCursor + 2);
    } else if (btlDebugCursor == 12) {
        DbgBtlPrintCursor(13, 15);
    } else {
        DbgBtlPrintCursor(13, btlDebugCursor + 4);
    }
    value = btlStageSetup.enemies;
    for (i = 0; i < 8; i++) {
        VPRINT((i + 10) | 0x30000, STR_00166A90, i, D_00165820[*value++]);
    }
    value = btlStageSetup.party;
    for (i = 0; i < 4; i++) {
        VPRINT((i + 10) | 0xF0000, STR_00166A90, i, D_001657F8[*value++]);
    }
    PRINT(0xF000F, STR_00166A98);
    switch (btlStageSetup.pace) {
        case 0:
            PRINT(0x100010, STR_00166AA8);
            break;
        case 1:
            PRINT(0x100010, STR_00166AB8);
            break;
        case 2:
            PRINT(0x100010, STR_00166AC8);
            break;
    }
    PRINT(0xF0011, STR_00166AD0, btlStageSetup.count);
    PRINT(0xF0012, STR_00166AE0, btlStageSetup.kind);
    VPRINT(0xF0013, STR_00166AE8, D_001656E0);
}
