#include "common.h"
#include "slots.h"

extern void MenuFreeTextures(s32);
extern void MenuSetupStatusLabels();
extern void FieldRunProgram(s32);

void FieldCallProgram(s32 arg0) {
    MenuFreeTextures(0x10);
    FieldRunProgram(arg0);
    MenuSetupStatusLabels();
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    u8 pad0[0x10];
    Vec position;
    u8 pad1C[0x20];
    f32 zoom;
} Camera;
extern void OccRotToVecStub(Vec *, Vec *);
extern void OccVecToRotStub(Vec *, Vec *);
extern void FldMoveCmdGlobalAdd11(s32, s32);
extern void FldMoveCmdGlobalAdd12(s32, f32);
extern void FieldDraw(void);
extern s32 CamScrExec(s32, u8 *, s32);
extern Camera *FldPointLightFindById(s32);
extern void FadeSet(u32, f32);
extern s32 gFieldBattleTransitionKind;
extern s32 gFieldDrawSuppressed;
extern s32 gFieldBattleTransitionFrame;
extern s32 gBattleTransitionCamScript;
extern s32 gBattleTransitionCamScriptAlt;
extern u8 camField[];
extern f32 gBattleTransitionSavedAngle[2];
extern f32 gBattleTransitionSavedColor;
extern f32 gBattleTransitionSavedColorAlt;

/* the effect between the field and a battle, one of five chosen by
   gFieldBattleTransitionKind; 1 when it has finished */
s32 FieldBattleTransitionTick(void) {
    Vec offset;
    Vec angle;
    Camera *camera;

    if (gFieldBattleTransitionKind < 4) {
        FieldDraw();
        switch (gFieldBattleTransitionKind) {
        case 0:
            gBattleTransitionCamScript = CamScrExec(gBattleTransitionCamScript, camField, 0);
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            gFieldBattleTransitionFrame++;
            if (gBattleTransitionCamScript == 0) {
                gFieldBattleTransitionFrame = 0;
                gBattleTransitionCamScript = 0x10;
                return 1;
            }
            break;
        case 1:
            gBattleTransitionCamScriptAlt = CamScrExec(gBattleTransitionCamScriptAlt, camField, 0);
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            gFieldBattleTransitionFrame++;
            if (gBattleTransitionCamScriptAlt == 0) {
                gFieldBattleTransitionFrame = 0;
                gBattleTransitionCamScriptAlt = 0x11;
                return 1;
            }
            break;
        case 2:
            camera = FldPointLightFindById(2);
            offset.x = -camera->position.x;
            offset.y = -camera->position.y;
            offset.z = -camera->position.z;
            OccRotToVecStub(&offset, &angle);
            if (gFieldBattleTransitionFrame == 0) {
                gBattleTransitionSavedAngle[0] = angle.x;
                gBattleTransitionSavedAngle[1] = angle.y;
                gBattleTransitionSavedColor = camera->zoom;
            }
            camera->zoom += 0.07f;
            angle.y += gFieldBattleTransitionFrame * 3;
            OccVecToRotStub(&angle, &offset);
            camera->position.x = offset.x;
            camera->position.y = offset.y;
            camera->position.z = offset.z;
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0xFFFFFF, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            if (gFieldBattleTransitionFrame == 45) {
                FldMoveCmdGlobalAdd11(0, 15);
            }
            gFieldBattleTransitionFrame++;
            if (gFieldBattleTransitionFrame > 60) {
                OccVecToRotStub((Vec *) gBattleTransitionSavedAngle, &offset);
                camera->position.x = offset.x;
                gFieldBattleTransitionFrame = 0;
                camera->position.y = offset.y;
                camera->position.z = offset.z;
                camera->zoom = gBattleTransitionSavedColor;
                return 1;
            }
            break;
        case 3:
            camera = FldPointLightFindById(1);
            if (gFieldBattleTransitionFrame == 0) {
                gBattleTransitionSavedColorAlt = camera->zoom;
            }
            camera->zoom += 0.08f;
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0xFFFFFF, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            if (gFieldBattleTransitionFrame == 45) {
                FldMoveCmdGlobalAdd11(0, 15);
            }
            gFieldBattleTransitionFrame++;
            if (gFieldBattleTransitionFrame > 60) {
                gFieldBattleTransitionFrame = 0;
                camera->zoom = gBattleTransitionSavedColorAlt;
                return 1;
            }
            break;
        }
    } else {
        if (gFieldBattleTransitionFrame == 0) {
            gsZoomTransitionStart();
            gFieldDrawSuppressed = 1;
            gFieldBattleTransitionFrame++;
            return 0;
        }
        gFieldBattleTransitionFrame++;
        if (gFieldBattleTransitionFrame != 15) {
            if (gFieldBattleTransitionFrame > 30) {
                gFieldBattleTransitionFrame = 0;
                gFieldDrawSuppressed = 0;
                return 1;
            }
        } else {
            FadeSet(0, 0.0f);
            FldMoveCmdGlobalAdd12(15, 1.0f);
        }
    }
    return 0;
}
