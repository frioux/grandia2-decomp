/* The field's states: playing a frame, changing map and drawing. */
#include "common.h"
#include "field_vec.h"
#include "slots.h"
#include "field_pad.h"
#include "field_light.h"
#include "field_party.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} TexVertex;

extern u8 gFieldMenuOpen;
void FadeGet(f32 *a, f32 *b);
void MsgClose(void);
extern u16 gMsgState;
extern volatile s32 gFieldVSyncCount;
extern volatile s32 gFieldVSyncTotal;
extern void MsgTick();
extern void SndUpdateEmitters();
extern void PartyCalcPass(Party *);
extern void PartyUpdate(Party *);
extern void ChrTenantUpdate();
extern void ChrTenantUpdateMotions();
extern void EvtAreaUpdate();
extern void EvtAreaClearMoveAll();
extern void OccUpdate();
extern void OccsUpdate();
extern void FieldMonsterContact();
extern void FieldTalk();
extern void FldTreasureSwitchTick();
extern void FldTreasureTakeUpdate();
extern void FldMoveCmdGlobalUpdate();
extern s32 MsgBlocksPlay();
extern s32 FieldErrorGet();
extern void FldObjClearAllMoves();
extern void FldObjUpdateMotions();
extern void CamUpdate();
extern void FldRainUpdate();
extern void ParticleUpdateAll();
extern void MiniGameUpdate();
extern void LaneGameUpdate();
extern s32 gFieldPlayFrames;
extern u8 gFieldAreaMapOpen;
extern u8 gFieldShopOpen;
extern u8 gFieldPlayFramesThisTick;
extern s8 gDebugFrameStepOn;
extern s32 FieldMapUnload(void);
extern s32 FieldMapLoadTick(void);
extern void FieldPlaceAtEntry(void);
extern s32 MsgRequest(s32, s32);
extern s32 MsgRunBuiltin(void);
extern void SndReleaseAll(void);
extern s32 EvtScnrFlagSet(s32, s32);
extern void SndApplyMapSettings(void);
extern void SndFadeOutSlots(void);
extern s32 MenuLoadResources(u8);
extern s32 FieldCompassCollectPlaces(void);
extern void PartyModelsSetup(void);
extern void ChrTenantLightsSetup(void);
extern void MapPathClearSlots(void);
extern s32 FldTreasureRestoreOpened(void);
extern void FldMoveCmdPoolClear(void);
extern void FldMoveCmdGuestFlyOff(s32);
extern void FldMoveCmdHoldInputDark(void);
extern s32 FieldCamGetZoomMode(void);
extern void FieldSetState(s32);
extern s32 ScriptFlagTestBit(s32, s32, s32);
extern void ScriptFlagsSet(s32, s32, s32);
extern s32 FieldPartyModelsRelease(void);
extern void CamRoomInit(void);
extern void FldPointLightApplyTime(void);
extern s32 FldBgReset(void);
extern s32 FldBgReadFile(void);
extern void FogApplyPreset(void);
extern s32 FldSkyLoadStep(void);
extern u8 *gSaveMenuSetPtr;
extern u32 gFieldMapChangeStep;
extern s32 gFieldMapChangeUnloaded;
extern s32 gFieldMapChangeWait;
extern s32 gFieldProgramArg;
extern s32 AreaMapOpen(void);
extern u32 gFieldMapChange1000Step;
extern s32 gFieldMapChange1000Unloaded;
extern s32 gFieldMapChange1000Wait;
extern s8 gDebugEnabled;
extern void EvtSystemFlagSet(s32, s32, s32);
extern void SndUpdateSlots(void);
extern void MenuApplyScreenOffset(void);
extern void FieldDebugMenu(void);
extern void FieldSoftReset(void);
extern void FieldStateBoot(void);
extern void FieldStateBattle(void);
extern s32 FieldGetState(void);
extern void FieldReadUpdate(void);
extern void ScreenFadeDrawAll(void);
extern void FogRestore(void);
extern s32 gFieldLoadingSignFreed;
extern void AreaMapUpdate();
extern void MsgBoxesClose(void);
extern void MsgPlaySound(s32);
extern void PartyPickTick(u8 *);
extern void MenuScreenFade(s32);
extern void MenuUpdate(void);
extern void ShopUpdate(void);
extern void FieldHeadIconsDraw(void);
extern s32 ScriptFlagsGet(s32, s32);
extern s32 FldInputLockGet(s32);
extern void CamPadUpdate(void);
extern u8 gPartyPickState[];
extern u16 gMenuPage;
extern u32 gFieldInputLock;
extern u8 gFieldShadowFlags;
extern s32 gFieldDrawTime;
extern s32 gFieldUpdateTime;
extern s32 gPerfMenuTicks;
extern s32 gFieldDrawSuppressed;
extern s8 gDebugShowEvtAreas;
extern s32 gCamFollowId;
extern u8 camField[];
extern u8 gFieldViewMatrix[];
extern u8 gFieldInvViewMatrix[];
extern void DebugDrawMapWalls(void);
extern void MsgAutoCloseHold(void);
extern void PartyDrawPass(Party *);
extern void ChrTenantDrawPass(void);
extern void EvtAreaDebugDrawList(s32);
extern void FldTreasureUpdate(void);
extern void FldObjDrawAll(void);
extern void CamFollowLeader(void);
extern void CamApply(u8 *);
extern void ViewFrustumUpdate(void);
extern void FldPointLightSetupRender(void);
extern void ShadowUpdateAngles(void);
extern void PartTexUpdateAll(void);
extern void FldBgDraw(void);
extern void FldRainDrawAll(void);
extern void FldLensFlareDraw(void);
extern void FldSkyDraw(void);
extern void ParticleDrawQuads(void);
extern TexVertex *gFieldWorkBuffer;
extern s32 FieldStaticAlloc32(s32);
extern u32 gBattleParams;
extern s32 gBattleBuffer;

void FieldStateMap1000(void);
s32 FieldStatePlay(void);
void FieldDrawLoadingSign(void);
void FieldFreeLoadingSign(void);
void FieldDraw(void);

s32 StateTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

/* for directions: w is 0 */
void VecAddDirState(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirState(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirState(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirState(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterDirState(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirState(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* for points: w is 1 */
void VecAddPointState(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointState(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

/* x = -w, w = x cut to a whole number */
void VecSwapXWState(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleState(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidState(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddState(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubState(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulState(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3State(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyState(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterState(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeState(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossState(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotState(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisState(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

/* counts the frames of the screen */
void FieldVSyncHandler(void) {
    gFieldVSyncCount += 1;
    gFieldVSyncTotal += 1;
}

/* one frame of the game moving */
void FieldPlayFrame(void) {
    FieldActor *leader;

    if (FieldErrorGet() == 0) {
        gFieldPlayFramesThisTick += 1;
        MiniGameUpdate();
        LaneGameUpdate();
        PartyCalcPass(&gParty);
        ChrTenantUpdateMotions();
        FldObjUpdateMotions();
        OccsUpdate();
        OccUpdate();
        FldRainUpdate();
        PartyUpdate(&gParty);
        EvtAreaUpdate();
        FieldTalk();
        FldTreasureTakeUpdate();
        FldTreasureSwitchTick();
        ChrTenantUpdate();
        FldMoveCmdGlobalUpdate();
        ParticleUpdateAll();
        if (gFieldPlayFrames != 0) {
            SndUpdateEmitters();
        }
        CamUpdate();
        FieldMonsterContact();
        if ((gFieldShopOpen == 0) && (gFieldAreaMapOpen != 2)) {
            MsgTick(2);
        }
        if (MsgBlocksPlay() != 0) {
            /* a message stops the leader */
            if (gParty.stopped == 0) {
                gParty.stopped = 1;
                leader = PartyMemberGet(0);
                leader->vector[0] = 0.0f;
                leader->vector[1] = 0.0f;
                leader->vector[2] = 0.0f;
            }
        } else if (gParty.stopped == 1) {
            gParty.stopped = 0;
        }
        EvtAreaClearMoveAll();
        FldObjClearAllMoves();
        gFieldPlayFrames += 1;
    }
}

/* with the debug menu, Y and X switch to stepping a frame at a time with A */
void FieldDebugStepFrame(void) {
    if ((gFieldPad->held & PAD_Y) && (gFieldPad->pressed & PAD_X)) {
        if (gDebugFrameStepOn == 1) {
            gDebugFrameStepOn = 0;
        } else {
            gDebugFrameStepOn = 1;
        }
    }
    if (gDebugFrameStepOn == 0) {
        if (gFieldPad->off & PAD_Y) {
            FieldPlayFrame();
            return;
        }
    } else if (gFieldPad->pressed & PAD_A) {
        FieldPlayFrame();
    }
}

/* state 1: the change to another map, a step a frame */
s32 FieldStateMapChange(void) {
    FieldActor *guest;

    switch (gFieldMapChangeStep) {
    case 0:
        EvtScnrFlagSet(0x8C5, 0);
        ScriptFlagsSet(0x1A, 7, 4);
        SndFadeOutSlots();
        gFieldVSyncCount = 0;
        gFieldMapChangeWait = 0;
        gFieldMapChangeStep++;
        break;
    case 1:
        if (gFieldMapChangeWait < 10) {
            gFieldMapChangeWait++;
            break;
        }
        if (gFieldMapChangeUnloaded == 0) {
            SndReleaseAll();
            FieldMapUnload();
            FldBgReset();
            FieldPartyModelsRelease();
            gFieldMapChangeUnloaded++;
        }
        if (FieldMapLoadTick() != 0) {
            gFieldMapChangeUnloaded = 0;
            gFieldMapChangeWait = 0;
            gFieldMapChangeStep++;
        }
        break;
    case 2:
        FieldCompassCollectPlaces();
        MsgRequest(0x1000, 0);
        gFieldMapChangeStep++;
        break;
    case 3:
        if (MsgBlocksPlay() == 1) {
            MsgTick();
            break;
        }
        MsgRunBuiltin();
        gFieldMapChangeStep++;
    case 4:
        if (MsgBlocksPlay() == 1) {
            MsgTick();
            break;
        }
        gFieldMapChangeStep++;
    case 5:
        if (FldSkyLoadStep() == 0) {
            break;
        }
        gFieldMapChangeStep++;
    case 6:
        if (FldBgReadFile() == 0) {
            break;
        }
        gFieldMapChangeStep++;
    case 7:
        if (MenuLoadResources(*gSaveMenuSetPtr) == 0) {
            break;
        }
        gFieldMapChangeStep++;
    case 8:
        MsgRequest(0x1001, 0);
        FldTreasureRestoreOpened();
        gFieldMapChangeStep++;
        break;
    case 9:
        FldMoveCmdPoolClear();
        PartyModelsSetup();
        ChrTenantLightsSetup();
        FieldPlaceAtEntry();
        SndApplyMapSettings();
        FldPointLightApplyTime();
        CamRoomInit();
        FogApplyPreset();
        MapPathClearSlots();
        gFieldMapChangeStep = 0;
        MsgTick();
        MsgRequest(0xE000, 0);
        if (PartyGetMemberById(1) != 0) {
            switch (FieldCamGetZoomMode()) {
            case 0:
                guest = PartyGetMemberById(9);
                guest->attr |= 1;
                if (ScriptFlagTestBit(0x19, 1, 0) != 0) {
                    FldMoveCmdGuestFlyOff(0x1E);
                }
                break;
            case 1:
                guest = PartyGetMemberById(9);
                guest->attr |= 1;
                break;
            default:
                guest = PartyGetMemberById(9);
            guest->attr &= ~1;
                break;
            }
        } else {
            guest = PartyGetMemberById(9);
            guest->attr &= ~1;
        }
        gFieldPlayFrames = 0;
        FieldSetState(2);
        ScriptFlagsSet(0x1A, 7, 0);
        gFieldProgramArg = 0;
        FldMoveCmdHoldInputDark();
        break;
    }
    return 0;
}

/* state 5: the change to a map numbered 0x1000 to 0x1FFF */
s32 FieldStateMapChange1000(void) {
    switch (gFieldMapChange1000Step) {
    case 0:
        EvtScnrFlagSet(0x8C5, 0);
        ScriptFlagsSet(0x1A, 7, 4);
        SndFadeOutSlots();
        FieldMapUnload();
        gFieldVSyncCount = 0;
        gFieldMapChange1000Wait = 0;
        gFieldMapChange1000Step++;
        break;
    case 1:
        if (gFieldMapChange1000Wait < 10) {
            gFieldMapChange1000Wait++;
            break;
        }
        if (gFieldMapChange1000Unloaded == 0) {
            SndReleaseAll();
            FieldMapUnload();
            FldBgReset();
            gFieldMapChange1000Unloaded++;
        }
        if (FieldMapLoadTick() != 0) {
            gFieldMapChange1000Unloaded = 0;
            gFieldMapChange1000Wait = 0;
            gFieldMapChange1000Step++;
        }
        break;
    case 2:
        MsgRequest(0x1000, 0);
        gFieldMapChange1000Step++;
        break;
    case 3:
        if (MsgBlocksPlay() == 1) {
            MsgTick();
            break;
        }
        if (MenuLoadResources(*gSaveMenuSetPtr) == 0) {
            break;
        }
        gFieldMapChange1000Step++;
    case 4:
        MsgRequest(0x1001, 0);
        gFieldMapChange1000Step++;
        break;
    case 5:
        if (AreaMapOpen() != 0) {
            gFieldMapChange1000Step = 0;
            gFieldPlayFrames = 0;
            FieldSetState(6);
            ScriptFlagsSet(0x1A, 7, 0);
        }
        break;
    }
    return 0;
}

/* always 0: the field has no reset buttons */
s32 FieldSoftResetRequested(void) {
    return 0;
}

/* Y, B and start on the second pad switch the debug menu */
void FieldDebugToggle(void) {
    if ((gFieldPad2->held & (PAD_Y | PAD_B)) == (PAD_Y | PAD_B) && (gFieldPad2->pressed & PAD_START)) {
        if (gDebugEnabled == 1) {
            gDebugEnabled = 0;
            EvtSystemFlagSet(0x19, 7, 0);
        } else if (ScriptFlagTestBit(0x19, 6, 1) != 0) {
            gDebugEnabled = ~gDebugEnabled & 1;
            EvtSystemFlagSet(0x19, 7, gDebugEnabled);
        }
    }
}

/* One frame of the field: docs/binaries.md. */
s32 FieldFrameTick(void) {
    s32 state;
    FieldPad *pad;

    (*(s32 (**)(void)) sdUpdateSlot)();
    FogRestore();
    MenuApplyScreenOffset();
    state = FieldGetState();
    gFieldPad2 = pad = (*(FieldPad *(**)(s32)) pdGetPeripheralSlot)(6);
    FieldDebugToggle();
    if (FieldSoftResetRequested() == 1) {
        FieldSoftReset();
    }
    if (FieldErrorGet() != 0) {
        (*(void (**)(s32, char *)) njPrintCSlot)(0xF000A, STR_002445F8);
        return 0;
    }
    if (gDebugEnabled == 1) {
        FieldDebugMenu();
    }
    switch (state) {
    case 0:
        FieldStateBoot();
        FieldDrawLoadingSign();
        break;
    case 1:
        FieldStateMapChange();
        if (gFieldLoadingSignFreed == 0) {
            FieldDrawLoadingSign();
        }
        break;
    case 2:
        if (gFieldLoadingSignFreed == 0) {
            FieldFreeLoadingSign();
        }
        gFieldLoadingSignFreed = 1;
        FieldStatePlay();
        break;
    case 3:
        FieldStateBattle();
        FldMoveCmdGlobalUpdate();
        break;
    case 4:
        break;
    case 5:
        FieldStateMapChange1000();
        break;
    case 6:
        FieldStateMap1000();
        break;
    }
    SndUpdateSlots();
    ScreenFadeDrawAll();
    FieldReadUpdate();
    return 0;
}

/* state 6: a frame of the maps numbered 0x1000 to 0x1FFF */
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
        /* matching quirk: the loop gives the disc's padding after the branch */
        do {
            gFieldInputLock = 0;
            if (MsgBlocksPlay() == 1 || EvtScnrFlagGet(0x8F0) == 1) {
                gFieldInputLock |= 3;
            }
        } while (0);
        gFieldInputLock |= FldInputLockGet(0);
        if (gDebugEnabled == 1) {
            if (gFieldPad->held & PAD_X) {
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
    if (gFieldPad->pressed & PAD_START) {
        if (!(gDebugEnabled == 1 && (gFieldPad->held & (PAD_Y | PAD_START)) == (PAD_Y | PAD_START)) && EvtScnrFlagGet(0x8F0) == 0) {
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

/* draws the field's frame, when nothing else owns the screen */
void FieldDraw(void) {
    if (gFieldDrawSuppressed == 0 && FieldErrorGet() == 0) {
        MsgAutoCloseHold();
        CamFollowLeader();
        CamApply(camField);
        njGetMatrix(gFieldViewMatrix);
        njSetMatrix(gFieldInvViewMatrix, gFieldViewMatrix);
        njInvertMatrix(gFieldInvViewMatrix);
        ViewFrustumUpdate();
        PartTexUpdateAll();
        FldPointLightSetupRender();
        ShadowUpdateAngles();
        njControl3D(0);
        ShadowUpdateAngles();
        PartyDrawPass(&gParty);
        ChrTenantDrawPass();
        FldTreasureUpdate();
        CamFollowRequest(gCamFollowId);
        njControl3D(0x2400);
        FldObjDrawAll();
        njControl3D(0);
        FldSkyDraw();
        FldBgDraw();
        ParticleDrawQuads();
        FldRainDrawAll();
        FldLensFlareDraw();
        if (gDebugShowEvtAreas == 1) {
            EvtAreaDebugDrawList(1);
        }
        DebugDrawMapWalls();
    }
}

/* Draws the 256 by 32 picture near the bottom of the screen. */
void FieldDrawLoadingSign(void) {
    f32 right;
    TexVertex *v = gFieldWorkBuffer;

    v[0].x = 420.0f;
    right = 676.0f;
    v[0].y = 410.0f;
    v[0].z = 1.0f;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[0].color = 0xFFFFFFFF;
    v[1].x = 420.0f;
    v[1].y = 442.0f;
    v[1].z = 1.0f;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[1].color = 0xFFFFFFFF;
    v[2].x = right;
    v[2].y = 410.0f;
    v[2].z = 1.0f;
    v[2].u = 1.0f;
    v[2].v = 0.0f;
    v[2].color = 0xFFFFFFFF;
    v[3].x = right;
    v[3].y = 442.0f;
    v[3].z = 1.0f;
    v[3].u = 1.0f;
    v[3].v = 1.0f;
    v[3].color = 0xFFFFFFFF;
    ((void (*)(TexVertex *, s32, s32, s32))(*(s32 *)njDrawTextureSlot))(v, 4, 0x1002, 0);
}

/* releases the loading sign's texture */
void FieldFreeLoadingSign(void) {
    TexEntry *entry = TexEntryFind(0x1002);

    if (entry != NULL) {
        (*(s32 (**)(TexEntry *))njReleaseTextureNumSlot)(entry);
        TexEntryClear(entry);
    }
}

void LightSetColorState(FieldLight *light, f32 x, f32 y, f32 z) {
    light->color[0] = x;
    light->color[1] = y;
    light->color[2] = z;
}

void FieldStateStub(void) {
}

void LightSetDirectionState(FieldLight *light, f32 *v) {
    light->direction[0] = *v++;
    light->direction[1] = v[0];
    light->direction[2] = v[1];
}

void LightGetDirectionState(FieldLight *light, f32 *out) {
    *out++ = light->direction[0];
    out[0] = light->direction[1];
    out[1] = light->direction[2];
}

void LightSetDirectionXYZState(FieldLight *light, f32 x, f32 y, f32 z) {
    light->direction[0] = x;
    light->direction[1] = y;
    light->direction[2] = z;
}

/* Writes all three to the same place. */
void LightGetDirectionXYZState(FieldLight *light, f32 *out) {
    *out = light->direction[0];
    *out = light->direction[1];
    *out = light->direction[2];
}

void LightSetIntensityState(FieldLight *light, f32 x, f32 y) {
    light->intensity[0] = x;
    light->intensity[1] = y;
}

void LightGetIntensityState(FieldLight *light, f32 *x, f32 *y) {
    *x = light->intensity[0];
    *y = light->intensity[1];
}

void LightSetSpotAnglesState(FieldLight *light, f32 x, f32 y) {
    light->spotAngle[0] = x;
    light->spotAngle[1] = y;
}

void LightSetRangeState(FieldLight *light, f32 x, f32 y) {
    light->range[0] = x;
    light->range[1] = y;
}

void LightSetPositionState(FieldLight *light, f32 *v) {
    light->pos[0] = *v++;
    light->pos[1] = v[0];
    light->pos[2] = v[1];
}

void LightGetPositionState(FieldLight *light, f32 *pos) {
    *pos++ = light->pos[0];
    pos[0] = light->pos[1];
    pos[1] = light->pos[2];
}

void LightSetPositionXYZState(FieldLight *light, f32 x, f32 y, f32 z) {
    light->pos[0] = x;
    light->pos[1] = y;
    light->pos[2] = z;
}

void LightGetPositionXYZState(FieldLight *light, f32 *x, f32 *y, f32 *z) {
    *x = light->pos[0];
    *y = light->pos[1];
    *z = light->pos[2];
}

void LightOnState(FieldLight *light) {
    light->flags |= 1;
}

void LightOffState(FieldLight *light) {
    light->flags &= ~1;
}

/* the block a battle's parameters are passed in */
s32 FieldBattleParamsAlloc(void) {
    gBattleBuffer = 0;
    return gBattleParams = FieldStaticAlloc32(0x228);
}
