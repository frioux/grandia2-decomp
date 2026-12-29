/* The ENV page of the battle's debug menu: fog and light, and its ENCOUNT page. */
#include "common.h"
#include "slots.h"
#include "btl_env.h"
#include "btl_pad.h"

extern s32 btlDebugCursor;
extern f32 btlCameraShotDistance;
extern char dbgEnvPageTitleText[];
extern char dbgEnvPageLine1Text[];
extern char dbgEnvPageLine2Text[];
extern char dbgEnvPageLine3Text[];
extern char dbgEnvPageFogNearText[];
extern char dbgEnvPageFogFarText[];
extern char dbgEnvPageFlareText[];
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
                envStageParam.flare += step * 0.01f;
                if (1.0f < envStageParam.flare) {
                envStageParam.flare = 1.0f;
            }
                if (envStageParam.flare < 0.0f) {
                envStageParam.flare = 0.0f;
            }
                break;
            case 6:
                envStageParam.shadowAlpha = (envStageParam.shadowAlpha + ((s32) (step * 16777216.0f))) & 0xFF000000;
                break;
            case 7:
                envStageParam.shadowRed = (envStageParam.shadowRed + ((s32) (step * 65536.0f))) & 0xFF0000;
                break;
            case 8:
                envStageParam.shadowGreen = (envStageParam.shadowGreen + ((s32) (step * 256.0f))) & 0xFF00;
                break;
            case 9:
                envStageParam.shadowBlue = (envStageParam.shadowBlue + ((s32) step)) & 0xFF;
                break;
        }
        if (btlDebugCursor < 5) {
            njGenerateFogTable3(btlFogTable, btlFogNear * BtlCamFovScale(), (btlFogFar - btlCameraShotDistance) + (btlCameraShotDistance * BtlCamFovScale()));
            btlFogPending = 1;
        }
    }
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x10007, dbgEnvPageTitleText);
    if (btlDebugCursor < 6) {
        DbgBtlPrintCursor(1, btlDebugCursor + 9);
    } else {
        DbgBtlPrintCursor(0x15, btlDebugCursor + 4);
    }
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x30009, dbgEnvPageLine1Text);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000A, dbgEnvPageLine2Text);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000B, dbgEnvPageLine3Text);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xC0009, btlFogRgb.r, 2);
    ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xC000A, btlFogRgb.g, 2);
    ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xC000B, btlFogRgb.b, 2);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000C, dbgEnvPageFogNearText, btlFogNear);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000D, dbgEnvPageFogFarText, btlFogFar);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000E, dbgEnvPageFlareText, envStageParam.flare);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x170009, STR_00166A10);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000A, STR_00166A18);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000B, STR_00166A20);
    ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000C, STR_00166A28);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x17000D, STR_00166A30);
    ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0x20000A, envStageParam.shadowAlpha >> 24, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0x20000B, envStageParam.shadowRed >> 16, 2);
    ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0x20000C, envStageParam.shadowGreen >> 8, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0x20000D, envStageParam.shadowBlue, 2);
}

extern char *dbgPartyNames[];
extern char *dbgEnemyNames[];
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
            } while (dbgEnemyNames[*value] == 0);
        } else if (btlDebugCursor < 12) {
            do {
                if (*value == 0) {
                    *value = 9;
                } else {
                    *value -= 1;
                }
            } while (dbgPartyNames[*value] == 0);
        } else if (btlDebugCursor == 12) {
            if (btlStageSetup.advantage <= 0) {
                btlStageSetup.advantage = 2;
            } else {
                btlStageSetup.advantage -= 1;
            }
        } else if (btlDebugCursor == 13) {
            if (btlStageSetup.stage < 2) {
                btlStageSetup.stage = 0x7F;
            } else {
                btlStageSetup.stage -= 1;
            }
        } else if (btlDebugCursor == 14) {
            if (btlStageSetup.view <= 0) {
                btlStageSetup.view = 7;
            } else {
                btlStageSetup.view -= 1;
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
            } while (dbgEnemyNames[*value] == 0);
        } else if (btlDebugCursor < 12) {
            do {
                if (*value == 9) {
                    *value = 0;
                } else {
                    *value += 1;
                }
            } while (dbgPartyNames[*value] == 0);
        } else if (btlDebugCursor == 12) {
            if (btlStageSetup.advantage >= 2) {
                btlStageSetup.advantage = 0;
            } else {
                btlStageSetup.advantage += 1;
            }
        } else if (btlDebugCursor == 13) {
            if (btlStageSetup.stage >= 0x80) {
                btlStageSetup.stage = 1;
            } else {
                btlStageSetup.stage += 1;
            }
        } else if (btlDebugCursor == 14) {
            if (btlStageSetup.view >= 7) {
                btlStageSetup.view = 0;
            } else {
                btlStageSetup.view += 1;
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
        VPRINT((i + 10) | 0x30000, STR_00166A90, i, dbgEnemyNames[*value++]);
    }
    value = btlStageSetup.party;
    for (i = 0; i < 4; i++) {
        VPRINT((i + 10) | 0xF0000, STR_00166A90, i, dbgPartyNames[*value++]);
    }
    PRINT(0xF000F, STR_00166A98);
    switch (btlStageSetup.advantage) {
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
    PRINT(0xF0011, STR_00166AD0, btlStageSetup.stage);
    PRINT(0xF0012, STR_00166AE0, btlStageSetup.view);
    VPRINT(0xF0013, STR_00166AE8, btlEnemyAltSet);
}
