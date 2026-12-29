#include "common.h"
#include "slots.h"

extern void MsgTick();
extern void SndUpdateEmitters();
extern void AreaMapUpdate();
extern void OccUpdate();
extern void OccsUpdate();
extern void FldMoveCmdGlobalUpdate();
extern s32 gFieldPlayFrames;
extern u8 gFieldAreaMapOpen;
extern u8 gFieldShopOpen;

void FieldStateMap1000(void) {
    FldMoveCmdGlobalUpdate();
    AreaMapUpdate();
    OccsUpdate();
    OccUpdate();
    SndUpdateEmitters();
    if ((gFieldShopOpen == 0) && (gFieldAreaMapOpen != 2)) {
        MsgTick(2);
    }
    gFieldPlayFrames += 1;
}

typedef struct {
    u8 pad0[8];
    u32 held;
    u32 down;
    u32 pressed;
} Pad;
extern void MsgBoxesClose(void);
extern void MsgClose(void);
extern void MsgPlaySound(s32);
extern s32 EvtScnrFlagGet(s32);
extern void PartyPickTick(u8 *);
extern void MenuScreenFade(s32);
extern void MenuUpdate(void);
extern void ShopUpdate(void);
extern void FieldHeadIconsDraw(void);
extern void FieldPlayFrame(void);
extern void FieldDebugStepFrame(void);
extern void FieldDraw(void);
extern s32 MsgBlocksPlay(void);
extern s32 FieldGetState(void);
extern s32 ScriptFlagsGet(s32, s32);
extern s32 FldInputLockGet(s32);
extern void CamPadUpdate(void);
extern void FadeGet(f32 *, f32 *);
extern Pad *gFieldPad;
extern u16 gMsgState;
extern u8 gPartyPickState[];
extern u8 gFieldMenuOpen;
extern u16 gMenuPage;
extern u32 gFieldInputLock;
extern s8 gDebugEnabled;
extern u8 gFieldShadowFlags;
extern s32 gFieldDrawTime;
extern s32 gFieldUpdateTime;
extern s32 gPerfMenuTicks;
extern u8 gFieldPlayFramesThisTick;

/* state 2: a frame of walking about, with the field menu and the shop */
s32 FieldStatePlay(void) {
    f32 x, y;
    s32 start;
    s32 moved;
    s32 before;

    start = syTmrGetCount();
    gFieldShadowFlags = 0;
    gFieldShadowFlags |= (~ScriptFlagsGet(0x18, 0xC0) >> 5) & 6;
    if (gFieldMenuOpen == 0) {
        /* the loop matches the disc's padding after the branch */
        do {
            gFieldInputLock = 0;
            if (MsgBlocksPlay() == 1 || EvtScnrFlagGet(0x8F0) == 1) {
                gFieldInputLock |= 3;
            }
        } while (0);
        gFieldInputLock |= FldInputLockGet(0);
        if (gDebugEnabled == 1) {
            if (gFieldPad->held & 0x400) {
                gFieldInputLock |= 1;
            }
            CamPadUpdate();
        }
    }
    gFieldPlayFramesThisTick = 0;
    if (gFieldMenuOpen == 0) {
        if (gDebugEnabled == 0) {
            FieldPlayFrame();
        } else {
            FieldDebugStepFrame();
        }
    }
    moved = syTmrGetCount();
    if (gFieldPad->pressed & 8) {
        if (!(gDebugEnabled == 1 && (gFieldPad->held & 0x208) == 0x208) && EvtScnrFlagGet(0x8F0) == 0) {
            if (gFieldMenuOpen != 0) {
                goto menu;
            }
            if (gMsgState != 0xFFFF) {
                if ((gMsgState & 0xF000) != 0xE000) {
                    goto open;
                }
                MsgBoxesClose();
                MsgClose();
            }
            FadeGet(&x, &y);
            {
                s32 state = FieldGetState();

                if (EvtScnrFlagGet(0x8F3) == 0 && EvtScnrFlagGet(0x8C5) == 0 && state == 2 && y == 0.0f) {
                    if (EvtScnrFlagGet(0x8F9) != 0) {
                        MsgPlaySound(4);
                    } else {
                        gFieldMenuOpen = 1;
                        gMenuPage = 0xFFFF;
                        MenuScreenFade(1);
                        MsgPlaySound(2);
                    }
                }
            }
        }
    }
open:
    if (gFieldMenuOpen != 0) {
    menu:
        MenuUpdate();
    } else if (gFieldShopOpen != 0) {
        ShopUpdate();
    }
    PartyPickTick(gPartyPickState);
    gPerfMenuTicks = syTmrDiffCount(moved, syTmrGetCount());
    before = syTmrGetCount();
    gFieldUpdateTime = syTmrDiffCount(start, before);
    if (gFieldMenuOpen < 2 && gFieldShopOpen < 2) {
        FieldDraw();
    }
    FieldHeadIconsDraw();
    gFieldDrawTime = syTmrDiffCount(before, syTmrGetCount());
    return 0;
}
