#include "common.h"
#include "slots.h"
#include "btl_dbg.h"
#include "btl_env.h"
extern f32 btlCameraShotDistance;
#include "btl_pad.h"
#include "btl_camera.h"

#define PRINT ((s32 (*)(s32, const char *, ...))*(s32 *)njPrintSlot)
#define VPRINT njPrint

/* The first page of the debug menu. */
NUMBER_STRINGS(STRINGS_50("a") STRINGS_10("b") STRINGS_10("c") STRINGS_10("d") STRINGS_5("e"))

void DbgBtlEnvMenu(void) {
    switch (btlFlags & 0xFFF0) {
    case DBG_CAMERA:
        DbgBtlCameraPage();
        return;
    case DBG_ENV_LIGHT:
        DbgBtlEnvLightPage();
        return;
    case DBG_FIELD:
        DbgBtlFieldPage();
        return;
    case DBG_FOG:
        DebugEnvPage();
        return;
    case DBG_TRACE_COLOR:
        DbgBtlTraceColorPage();
        return;
    case DBG_ENCOUNT:
        DebugEncountPage();
        return;
    }
    DBG_MOVE_CURSOR(6)
    if (btlPads[1].pressed & PAD_A) {
        switch (btlDebugCursor) {
        case 0:
            DBG_OPEN_PAGE(DBG_CAMERA);
            break;
        case 1:
            DBG_OPEN_PAGE(DBG_ENV_LIGHT);
            break;
        case 2:
            DBG_OPEN_PAGE(DBG_FIELD);
            break;
        case 3:
            DBG_OPEN_PAGE(DBG_FOG);
            break;
        case 4:
            DBG_OPEN_PAGE(DBG_TRACE_COLOR);
            break;
        case 5:
            DBG_OPEN_PAGE(DBG_ENCOUNT);
            break;
        }
    }
    njPrint(AT(1, 7), STR_00166930);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    njPrint(AT(3, 9), STR_00166940);
    njPrint(AT(3, 10), STR_00166950);
    njPrint(AT(3, 11), STR_00166960);
    njPrint(AT(3, 12), STR_00166970);
    njPrint(AT(3, 13), STR_00166978);
    njPrint(AT(3, 14), STR_00166980);
}

/* The ENV page of the battle's debug menu: fog and light, and its ENCOUNT page. */

/*
 * The strings from STR_00166A10 on are this file's literals: gcse orders the
 * addresses it moves by the names of the literals, which are numbered through
 * the whole file, and DebugEncountPage needs two to five of them before its own.
 */

void DebugEnvPage(void) {
    f32 step;
    DBG_MOVE_CURSOR(10) else
        if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
        step = 1.0f;
        if (btlPads[1].held & PAD_A) {
            step = 10.0f;
            if (((u32) (btlDebugCursor - 3)) >= 3) {
                step = 16.0f;
            }
        }
        if (btlPads[1].pressed & PAD_LEFT) {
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
    njPrint(AT(1, 7), STR_001669A8);
    if (btlDebugCursor < 6) {
        DbgBtlPrintCursor(1, btlDebugCursor + 9);
    } else {
        DbgBtlPrintCursor(21, btlDebugCursor + 4);
    }
    njPrint(AT(3, 9), STR_001669B0);
    njPrint(AT(3, 10), STR_001669C0);
    njPrint(AT(3, 11), STR_001669D0);
    njPrintH(AT(12, 9), btlFogRgb.r, 2);
    njPrintH(AT(12, 10), btlFogRgb.g, 2);
    njPrintH(AT(12, 11), btlFogRgb.b, 2);
    njPrint(AT(3, 12), STR_001669E0, btlFogNear);
    njPrint(AT(3, 13), STR_001669F0, btlFogFar);
    njPrint(AT(3, 14), STR_00166A00, envStageParam.flare);
    njPrint(AT(23, 9), STR_00166A10);
    njPrint(AT(23, 10), STR_00166A18);
    njPrint(AT(23, 11), STR_00166A20);
    njPrint(AT(23, 12), STR_00166A28);
    njPrint(AT(23, 13), STR_00166A30);
    njPrintH(AT(32, 10), envStageParam.shadowAlpha >> 24, 2);
    njPrintH(AT(32, 11), envStageParam.shadowRed >> 16, 2);
    njPrintH(AT(32, 12), envStageParam.shadowGreen >> 8, 2);
    njPrintH(AT(32, 13), envStageParam.shadowBlue, 2);
}

extern char *D_001657F8[];
extern char *D_00165820[];

/*
 * Edits the enemies, the party, who has the jump and the stage of the next
 * fight. Declared as returning a value, which it never does.
 */
s32 DebugEncountPage(void) {
    u8 *value;
    s32 i;
    value = btlDebugCursor < 8 ? &btlStageSetup.enemies[btlDebugCursor] : &btlStageSetup.party[btlDebugCursor - 8];
    if (btlDebugPadPressed & PAD_UP) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 15;
        }
    } else if (btlDebugPadPressed & PAD_DOWN) {
        if (++btlDebugCursor >= 16) {
            btlDebugCursor = 0;
        }
    } else if (btlDebugPadPressed & PAD_LEFT) {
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
    } else if (btlDebugPadPressed & PAD_RIGHT) {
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
    njPrint(AT(1, 7), STR_00166A68);
    njPrint(AT(3, 9), STR_00166A78);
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
        njPrint(AT(3, i + 10), STR_00166A90, i, D_00165820[*value++]);
    }
    value = btlStageSetup.party;
    for (i = 0; i < 4; i++) {
        njPrint(AT(15, i + 10), STR_00166A90, i, D_001657F8[*value++]);
    }
    njPrint(AT(15, 15), STR_00166A98);
    switch (btlStageSetup.advantage) {
        case 0:
            njPrint(AT(16, 16), STR_00166AA8);
            break;
        case 1:
            njPrint(AT(16, 16), STR_00166AB8);
            break;
        case 2:
            njPrint(AT(16, 16), STR_00166AC8);
            break;
    }
    njPrint(AT(15, 17), STR_00166AD0, btlStageSetup.stage);
    njPrint(AT(15, 18), STR_00166AE0, btlStageSetup.view);
    njPrint(AT(15, 19), STR_00166AE8, btlEnemyAltSet);
}

