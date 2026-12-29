/* The ENV page of the battle's debug menu: fog and light, and its ENCOUNT page. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00110F20;
typedef struct  {
    u8 b : 8, g : 8, r : 8, a : 8;
} FogColor;
typedef struct  {
    u8 pad0[0x2C];
    f32 level;
    u8 pad30[0xC];
    u32 colour[3];
    u32 unk48;
} EnvStage;
extern Pad00110F20 btlPads[];
extern s32 btlDebugCursor;
extern FogColor btlFogRgb;
extern f32 btlFogNear;
extern f32 btlFogFar;
extern EnvStage envStageParam;
extern s32 btlFogTable[];
extern f32 btlCameraShotDistance;
extern s32 btlFogPending;
extern char D_001669A8[];
extern char D_001669B0[];
extern char D_001669C0[];
extern char D_001669D0[];
extern char D_001669E0[];
extern char D_001669F0[];
extern char D_00166A00[];
/*
 * The strings from STR_00166A10 on are this file's literals: gcse orders the
 * addresses it moves by the names of the literals, which are numbered through
 * the whole file, and DebugEncountPage needs two to five of them before its own.
 */
extern f32 BtlCamFovScale(void);
extern void DbgBtlPrintCursor(s32, s32);

void DebugEnvPage(void) {
    f32 step;
    if (btlPads[1].pressed & 0x10) {
        if ((--btlDebugCursor) < 0) {
            btlDebugCursor = 9;
        }
    } else
        if (btlPads[1].pressed & 0x20) {
        if ((++btlDebugCursor) >= 10) {
            btlDebugCursor = 0;
        }
    } else
        if (btlPads[1].pressed & 0xC0) {
        step = 1.0f;
        if (btlPads[1].held & 4) {
            step = 10.0f;
            if (((u32) (btlDebugCursor - 3)) >= 3) {
                step = 16.0f;
            }
        }
        if (btlPads[1].pressed & 0x40) {
            step = -step;
        }
        switch (btlDebugCursor) {
            case 0:
                btlFogRgb.r += (s32) step;
                break;
            case 1:
                btlFogRgb.g += (s32) step;
                break;
            case 2:
                btlFogRgb.b += (s32) step;
                break;
            case 3:
                btlFogNear += step * 100.0f;
                break;
            case 4:
                btlFogFar += step * 100.0f;
                break;
            case 5:
                envStageParam.level += step * 0.01f;
                if (1.0f < envStageParam.level) {
                envStageParam.level = 1.0f;
            }
                if (envStageParam.level < 0.0f) {
                envStageParam.level = 0.0f;
            }
                break;
            case 6:
                envStageParam.colour[0] = (envStageParam.colour[0] + ((s32) (step * 16777216.0f))) & 0xFF000000;
                break;
            case 7:
                envStageParam.colour[1] = (envStageParam.colour[1] + ((s32) (step * 65536.0f))) & 0xFF0000;
                break;
            case 8:
                envStageParam.colour[2] = (envStageParam.colour[2] + ((s32) (step * 256.0f))) & 0xFF00;
                break;
            case 9:
                envStageParam.unk48 = (envStageParam.unk48 + ((s32) step)) & 0xFF;
                break;
        }
        if (btlDebugCursor < 5) {
            njGenerateFogTable3(btlFogTable, btlFogNear * BtlCamFovScale(), (btlFogFar - btlCameraShotDistance) + (btlCameraShotDistance * BtlCamFovScale()));
            btlFogPending = 1;
        }
    }
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x10007, D_001669A8);
    if (btlDebugCursor < 6) {
        DbgBtlPrintCursor(1, btlDebugCursor + 9);
    } else {
        DbgBtlPrintCursor(0x15, btlDebugCursor + 4);
    }
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x30009, D_001669B0);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000A, D_001669C0);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000B, D_001669D0);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xC0009, btlFogRgb.r, 2);
    ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xC000A, btlFogRgb.g, 2);
    ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xC000B, btlFogRgb.b, 2);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000C, D_001669E0, btlFogNear);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000D, D_001669F0, btlFogFar);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000E, D_00166A00, envStageParam.level);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170009, STR_00166A10);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000A, STR_00166A18);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000B, STR_00166A20);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000C, STR_00166A28);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000D, STR_00166A30);
    ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0x20000A, envStageParam.colour[0] >> 24, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0x20000B, envStageParam.colour[1] >> 16, 2);
    ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0x20000C, envStageParam.colour[2] >> 8, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0x20000D, envStageParam.unk48, 2);
}

typedef struct {
    s32 count;                  /* +0x0 */
    s32 kind;                   /* +0x4 */
    s32 pace;                   /* +0x8 */
    s32 unkC;                   /* +0xC */
    u8 party[4];                /* +0x10 */
    u8 enemies[8];              /* +0x14 */
} Setup00111550;

extern u32 btlDebugPadPressed;
extern Setup00111550 btlStageSetup;
extern s32 btlEnemyAltSet;
extern char *D_001657F8[];
extern char *D_00165820[];
extern void DbgBtlPrintCursor(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...))*(s32 *)njPrintSlot)
#define VPRINT ((void (*)(s32, const char *, ...))*(s32 *)njPrintSlot)

/*
 * Edits the enemies, the party, who has the jump and the stage of the next
 * fight. Declared as returning a value, which it never does.
 */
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
            btlEnemyAltSet ^= 1;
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
            btlEnemyAltSet ^= 1;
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
    VPRINT(0xF0013, STR_00166AE8, btlEnemyAltSet);
}
