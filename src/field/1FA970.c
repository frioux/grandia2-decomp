#include "common.h"
#include "slots.h"

// score 20: one call through the table takes v0 where this takes v1

extern s32 gFieldDrawSuppressed;
extern s8 gDebugShowEvtAreas;
extern s32 gCamFollowId;
extern u8 gParty[];
extern u8 camField[];
extern u8 gFieldViewMatrix[];
extern u8 gFieldInvViewMatrix[];
extern void DebugDrawMapWalls(void);
extern void MsgAutoCloseHold(void);
extern void PartyDrawPass(u8 *);
extern void ChrTenantDrawPass(void);
extern void EvtAreaDebugDrawList(s32);
extern void FldTreasureUpdate(void);
extern s32 FieldErrorGet(void);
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
        PartyDrawPass(gParty);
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
