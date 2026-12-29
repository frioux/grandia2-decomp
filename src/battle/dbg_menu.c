#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"
#include "btl_dbg.h"
#include "btl_unit.h"
#include "btl_options.h"

/* The debug menu's cursor and toggles. */

extern s32 btlVblankCount;

void DbgBtlPrintCursor(s16 x, s32 y) {
    mDebugPrint((x << 16) | y, (btlVblankCount & 31) < 16 ? STR_001663A0 : STR_001663A8);
    NO_TAIL_CALL();
}

void DbgBtlPrintOnOff(s16 x, s32 y, s32 on) {
    mDebugPrint((x << 16) | y, !on ? STR_001663B0 : STR_001663B8, on);
    NO_TAIL_CALL();
}

/* Puts the menus' selections back to their first entries. */
static inline void DbgBtlMenuReset(void) {
    btlDebugItem = btlDebugCursor = btlDebugUnit = btlDebugColumn[0] = btlDebugColumn[1] = btlDebugColumn[2] =
        btlDebugColumn[3] = 0;
}

void DbgBtlMenuUpdate(void) {
    s32 total, free;
    s32 mode;
    s32 shift;
    if (((btlSaveStatus.SAVE_DEBUG & SAVE_DEBUG_ALLOWED) && ((btlPads[1].held & (PAD_B | PAD_Y)) == (PAD_B | PAD_Y))) &&
        (btlPads[1].pressed & PAD_START)) {
        btlSaveStatus.SAVE_DEBUG ^= SAVE_DEBUG_ON;
    }
    if (!(btlSaveStatus.SAVE_DEBUG & SAVE_DEBUG_ON)) {
        return;
    }
    if (!(btlFlags & DBG_PAGE)) {
        if (btlPads[1].pressed & PAD_X) {
            btlFlags |= DBG_MENU;
            DbgBtlMenuReset();
        }
        return;
    }
    if (btlPads[1].pressed & PAD_B) {
        if (btlFlags & DBG_PAGE) {
            if (!(btlFlags & BTL_CAMERA_FREE)) {
                mode = btlFlags;
                for (shift = 0; !(mode & 0xF); shift += 4) {
                    mode >>= 4;
                }
                mode &= 0xFFFFFFF0;
                btlFlags = mode << shift;
                DbgBtlMenuReset();
            }
        }
    } else if (btlPads[1].pressed & PAD_X) {
        btlFlags ^= BTL_CAMERA_FREE;
    }
    if (btlFlags & BTL_CAMERA_FREE) {
        DbgBtlCameraPage();
        return;
    }
    if ((btlFlags & DBG_PAGE) == DBG_MENU) {
        DBG_MOVE_CURSOR(4)
        if (btlPads[1].pressed & PAD_A) {
            btlFlags += (btlDebugCursor + 1) << 8;
            DbgBtlMenuReset();
        }
        njPrint(AT(1, 7), STR_001663C0);
        DbgBtlPrintCursor(1, btlDebugCursor + 9);
        njPrint(AT(3, 9), STR_001663D0);
        njPrint(AT(3, 10), STR_001663D8);
        njPrint(AT(3, 11), STR_001663E8);
        njPrint(AT(3, 12), STR_001663F8);
        njPrint(AT(16, 7), STR_00166408);
        njPrint(AT(16, 8), STR_00166420);
        syMallocStat(&total, &free);
        njPrint(AT(22, 10), STR_00166438, total);
        njPrint(AT(22, 11), STR_00166448, free);
        njPrint(AT(22, 12), STR_00166458, njCalcTexture(0));
        njPrint(AT(22, 13), STR_00166448, njCalcTexture(1));
        return;
    }
    switch (btlFlags & 0xFF00) {
    case DBG_ENV:
        DbgBtlEnvMenu();
        break;
    case DBG_CHAR:
        DbgBtlCharMenu();
        break;
    case DBG_ETC:
        DebugEtcMenu();
        break;
    case DBG_SWITCH:
        DbgBtlSwitchMenu();
        break;
    }
}
