/* The debug menu's cursor and toggles. */
#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

#define PRINT ((s32 (*)(s32, const char *, ...))*(s32 *)njPrintSlot)

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad0010E3F0;

extern s32 btlVblankCount;
extern char D_001663A0[];
extern char D_001663A8[];
extern char D_001663B0[];
extern char D_001663B8[];
extern volatile u32 btlFlags;
extern Pad0010E3F0 btlPads[];
extern u8 btlOptions[];
extern s32 btlDebugItem;
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern s32 btlDebugColumn[];
extern char D_001663C0[];
extern char D_001663D0[];
extern char D_001663D8[];
extern char D_001663E8[];
extern char D_001663F8[];
extern char D_00166408[];
extern char D_00166420[];
extern char D_00166438[];
extern char D_00166448[];
extern char D_00166458[];
extern void DbgBtlEnvMenu(void);
extern void DbgBtlCharMenu(void);
extern void DebugEtcMenu(void);
extern void DbgBtlSwitchMenu(void);
extern void DbgBtlCameraPage(void);

void DbgBtlPrintCursor(s16 x, s32 y) {
    mDebugPrint((x << 16) | y, (btlVblankCount & 0x1F) < 16 ? D_001663A0 : D_001663A8);
    NO_TAIL_CALL();
}

void DbgBtlPrintOnOff(s16 x, s32 y, s32 on) {
    mDebugPrint((x << 16) | y, !on ? D_001663B0 : D_001663B8, on);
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
    if (((btlOptions[0x53D] & 0x40) && ((btlPads[1].held & 0x202) == 0x202)) && (btlPads[1].pressed & 8)) {
        btlOptions[0x53D] ^= 0x80;
    }
    if (!(btlOptions[0x53D] & 0x80)) {
        return;
    }
    if (!(btlFlags & 0xFFFF)) {
        if (btlPads[1].pressed & 0x400) {
            btlFlags |= 0x1000;
            DbgBtlMenuReset();
        }
        return;
    }
    if (btlPads[1].pressed & 2) {
        if (btlFlags & 0xFFFF) {
            if (!(btlFlags & 0x10000)) {
                mode = btlFlags;
                for (shift = 0; !(mode & 0xF); shift += 4) {
                    mode >>= 4;
                }
                mode &= 0xFFFFFFF0;
                btlFlags = mode << shift;
                DbgBtlMenuReset();
            }
        }
    } else if (btlPads[1].pressed & 0x400) {
        btlFlags ^= 0x10000;
    }
    if (btlFlags & 0x10000) {
        DbgBtlCameraPage();
        return;
    }
    if ((btlFlags & 0xFFFF) == 0x1000) {
        if (btlPads[1].pressed & 0x10) {
            if (--btlDebugCursor < 0) {
                btlDebugCursor = 3;
            }
        } else if (btlPads[1].pressed & 0x20) {
            if (++btlDebugCursor >= 4) {
                btlDebugCursor = 0;
            }
        }
        if (btlPads[1].pressed & 4) {
            btlFlags += (btlDebugCursor + 1) << 8;
            DbgBtlMenuReset();
        }
        PRINT(0x10007, D_001663C0);
        DbgBtlPrintCursor(1, btlDebugCursor + 9);
        PRINT(0x30009, D_001663D0);
        PRINT(0x3000A, D_001663D8);
        PRINT(0x3000B, D_001663E8);
        PRINT(0x3000C, D_001663F8);
        PRINT(0x100007, D_00166408);
        ((void (*)(s32, const char *, ...))*(s32 *)njPrintSlot)(0x100008, D_00166420);
        syMallocStat(&total, &free);
        PRINT(0x16000A, D_00166438, total);
        PRINT(0x16000B, D_00166448, free);
        PRINT(0x16000C, D_00166458, njCalcTexture(0));
        PRINT(0x16000D, D_00166448, njCalcTexture(1));
        return;
    }
    switch ((s32) btlFlags & 0xFF00) {
        case 0x1100:
            DbgBtlEnvMenu();
            break;
        case 0x1200:
            DbgBtlCharMenu();
            break;
        case 0x1300:
            DebugEtcMenu();
            break;
        case 0x1400:
            DbgBtlSwitchMenu();
            break;
    }
}
