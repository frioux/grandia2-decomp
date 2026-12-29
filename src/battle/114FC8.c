#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

extern void BtlFreeMemory(void);

void BtlMovieFreeCallback(s32 arg0, s32 arg1) {
    if (arg1 == -0x17 || arg1 == -0x21) {
        BtlFreeMemory();
    }
}

typedef struct Player00114E50 Player00114E50;

typedef struct {
    u8 pad0[0x14];
    void (*destroy)(Player00114E50 *);
    void (*start)(Player00114E50 *, s32);
    void (*stop)(Player00114E50 *);
    s32 (*getStatus)(Player00114E50 *);
    u8 pad24[4];
    void (*setLoop)(Player00114E50 *, s32);
} PlayerFuncs00114E50;

struct Player00114E50 {
    PlayerFuncs00114E50 *funcs;
};

extern s32 btlMovieReady;
extern Player00114E50 *btlMoviePlayer;
extern void BattleFree(void *);

typedef struct {
    s32 unk0;
    s32 size;
    s32 width;
    s32 height;
    s32 unk10;
    void *buffer;
    s32 workSize;
    s32 unk1C;
    s32 unk20;
} Params00114FF0;

extern s32 btlAbortStatus;
extern Params00114FF0 btlMovieParams;
extern void *BattleAlloc(s32);
extern void BtlMovieErrorCallback(void);

void BtlMoviePlay(s32 file, s32 type) {
    if ((btlMovieReady != 0) && (btlAbortStatus == 0)) {
        if (btlMoviePlayer != 0) {
            BattleFree(btlMovieParams.buffer);
            btlMoviePlayer->funcs->stop(btlMoviePlayer);
            btlMoviePlayer->funcs->destroy(btlMoviePlayer);
        }
        ((s32 (*)(void *, s32, s32)) *(s32 *)memsetSlot)(&btlMovieParams, 0, sizeof(btlMovieParams));
        btlMovieParams.unk0 = 2;
        btlMovieParams.unk1C = 1;
        btlMovieParams.size = 0x258000;
        btlMovieParams.unk20 = type;
        switch (type) {
            case 0:
            case 1:
            case 2:
                btlMovieParams.width = 0x140;
                break;
            default:
                btlMovieParams.width = 0x100;
                break;
        }
        btlMovieParams.height = 0xF0;
        btlMovieParams.unk10 = 4;
        btlMovieParams.workSize = ((s32 (*)(Params00114FF0 *)) *(s32 *)func_002564F0_2Slot)(&btlMovieParams);
        btlMovieParams.buffer = BattleAlloc(btlMovieParams.workSize);
        btlMoviePlayer = ((Player00114E50 *(*)(Params00114FF0 *)) *(s32 *)func_00256558_2Slot)(&btlMovieParams);
        if (btlMoviePlayer == 0) {
            while (1) {
            }
        }
        ((void (*)(Player00114E50 *, s32)) *(s32 *)func_00256A70_2Slot)(btlMoviePlayer, 0);
        ((void (*)(void (*)(void), Player00114E50 **)) *(s32 *)func_00256750_2Slot)(BtlMovieErrorCallback, &btlMoviePlayer);
        btlMoviePlayer->funcs->setLoop(btlMoviePlayer, 1);
        ((void (*)(Player00114E50 *, s32)) *(s32 *)movSetVisibleSlot)(btlMoviePlayer, 0);
        btlMoviePlayer->funcs->start(btlMoviePlayer, file);
    }
}

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad001151D0;

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 x;                  /* +0x8 */
    f32 y;                  /* +0xC */
    f32 width;              /* +0x10 */
    f32 height;             /* +0x14 */
    f32 scale;              /* +0x18 */
} Screen001151D0;

typedef struct {
    s32 file;
    s32 type;
} Movie001151D0;

extern Pad001151D0 btlPads[];
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern s32 dbgBtlMovieLoopWait;
extern Movie001151D0 dbgBtlMovieList[];
extern Screen001151D0 btlMovieView;
extern char dbgMoviePageTitleText[];
extern char dbgMoviePageLine1Text[];
extern char dbgMoviePageLine2Text[];
extern char dbgMoviePageDebugUnitText[];
extern char dbgMoviePageUnk0Text[];
extern char dbgMoviePageUnk4Text[];
extern char dbgMoviePageXText[];
extern char dbgMoviePageYText[];
extern char dbgMoviePageScaleText[];
extern char dbgMoviePageWidthText[];
extern char dbgMoviePageHeightText[];
extern void BtlMovieInit(void);
extern void BtlMovieExit(void);
extern void DbgBtlPrintCursor(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)
#define CORNER(n, px, py) \
    ((void (*)(Player00114E50 *, s32, f32, f32, f32)) *(s32 *)func_00256BA0_2Slot)(btlMoviePlayer, n, px, py, btlMovieView.scale)

/* The debug menu's movie player. */
void DbgBtlMoviePage(void) {
    f32 step;
    s32 status;

    if (btlPads[1].pressed & 0x10) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 8;
        }
    } else if (btlPads[1].pressed & 0x20) {
        if (++btlDebugCursor >= 9) {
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
        case 0:
            if (btlMovieReady == 0) {
                BtlMovieInit();
            } else {
                BtlMovieExit();
            }
            break;
        case 1:
            if (step < 0.0f) {
                if (--btlDebugUnit < 0) {
                    btlDebugUnit = 0;
                }
            } else {
                if (++btlDebugUnit > 0) {
                    btlDebugUnit = 0;
                }
            }
            break;
        case 2:
            btlMovieView.unk0 = (s32)((f32)btlMovieView.unk0 + step);
            if (btlMovieView.unk0 < 0) {
                btlMovieView.unk0 = 0;
            } else if (btlMovieView.unk0 >= 0x100) {
                btlMovieView.unk0 = 0xFF;
            }
            break;
        case 3:
            btlMovieView.unk4 = (s32)((f32)btlMovieView.unk4 + step);
            if (btlMovieView.unk4 < 0) {
                btlMovieView.unk4 = 0;
            } else if (btlMovieView.unk4 >= 0x100) {
                btlMovieView.unk4 = 0xFF;
            }
            break;
        case 4:
            btlMovieView.x += step;
            break;
        case 5:
            btlMovieView.y += step;
            break;
        case 6:
            btlMovieView.scale += step * 10.0f;
            if (btlMovieView.scale < 1.0f) {
                btlMovieView.scale = 1.0f;
            }
            break;
        case 7:
            btlMovieView.width += step;
            break;
        case 8:
            btlMovieView.height += step;
            break;
        }
        if (btlMoviePlayer != 0) {
            ((void (*)(Player00114E50 *, s32)) *(s32 *)movSetBrightnessSlot)(btlMoviePlayer, btlMovieView.unk0);
            ((void (*)(Player00114E50 *, s32)) *(s32 *)movSetDarknessSlot)(btlMoviePlayer, btlMovieView.unk4);
            CORNER(0, btlMovieView.x, btlMovieView.y);
            CORNER(1, btlMovieView.x + btlMovieView.width, btlMovieView.y);
            CORNER(2, btlMovieView.x, btlMovieView.y + btlMovieView.height);
            CORNER(3, btlMovieView.x + btlMovieView.width, btlMovieView.y + btlMovieView.height);
        }
    }
    if (btlMovieReady == 0) {
        btlDebugCursor = 0;
    }
    if (btlPads[1].pressed & 4) {
        switch (btlDebugCursor) {
        case 0:
            if (btlMovieReady == 0) {
                BtlMovieInit();
            } else {
                BtlMovieExit();
            }
            break;
        case 1:
            BtlMoviePlay(dbgBtlMovieList[btlDebugUnit].file, dbgBtlMovieList[btlDebugUnit].type);
            dbgBtlMovieLoopWait = 1;
            break;
        }
    }
    PRINT(0x10007, dbgMoviePageTitleText);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    if (btlMovieReady == 0) {
        PRINT(0x30009, dbgMoviePageLine1Text);
    } else {
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x30009, dbgMoviePageLine2Text);
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000A, dbgMoviePageDebugUnitText, btlDebugUnit, dbgBtlMovieList[btlDebugUnit].file);
        PRINT(0x3000B, dbgMoviePageUnk0Text, btlMovieView.unk0);
        PRINT(0x3000C, dbgMoviePageUnk4Text, btlMovieView.unk4);
        PRINT(0x3000D, dbgMoviePageXText, btlMovieView.x);
        PRINT(0x3000E, dbgMoviePageYText, btlMovieView.y);
        PRINT(0x3000F, dbgMoviePageScaleText, btlMovieView.scale);
        PRINT(0x30010, dbgMoviePageWidthText, btlMovieView.width);
        PRINT(0x30011, dbgMoviePageHeightText, btlMovieView.height);
    }
    if (btlMoviePlayer != 0) {
        status = btlMoviePlayer->funcs->getStatus(btlMoviePlayer);
        if (dbgBtlMovieLoopWait > 0 && status == 2) {
            if (++dbgBtlMovieLoopWait >= 16) {
                btlMoviePlayer->funcs->setLoop(btlMoviePlayer, 0);
                ((void (*)(Player00114E50 *, s32)) *(s32 *)movSetBrightnessSlot)(btlMoviePlayer, btlMovieView.unk0);
                ((void (*)(Player00114E50 *, s32)) *(s32 *)movSetDarknessSlot)(btlMoviePlayer, btlMovieView.unk4);
                ((void (*)(Player00114E50 *, f32, f32)) *(s32 *)movSetPositionSlot)(btlMoviePlayer, btlMovieView.x, btlMovieView.y);
                ((void (*)(Player00114E50 *, f32, f32)) *(s32 *)movSetSizeSlot)(btlMoviePlayer, btlMovieView.width, btlMovieView.height);
                ((void (*)(Player00114E50 *, f32)) *(s32 *)movSetDepthSlot)(btlMoviePlayer, btlMovieView.scale);
                ((void (*)(Player00114E50 *, s32)) *(s32 *)movSetVisibleSlot)(btlMoviePlayer, 1);
                dbgBtlMovieLoopWait = 0;
            }
        }
    }
}
