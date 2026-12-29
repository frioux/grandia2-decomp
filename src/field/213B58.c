#include "common.h"
#include "field_camera.h"

extern s32 gCamTiltMode;
extern s32 DebugGetMode();
extern void DebugMoveLeaderHeight();
extern void CamPadTurnUpdate();
extern void CamPadTiltStart(CamPad *, FieldCamera *);
extern CamPad *gFieldPad;

void CamTiltModeClear(void) {
    gCamTiltMode = 0;
}

void CamPadUpdate(void) {
    FieldCamera *camera;

    camera = CamGet();
    CamPadTiltStart(gFieldPad, camera);
    CamPadZoom(gFieldPad, camera);
    CamPadTilt(gFieldPad, camera);
    DebugMoveLeaderHeight();
    if ((gFieldPad->held & CAM_PAD_STICK) && (DebugGetMode() == 0)) {
        CamPadTurnUpdate();
    }
}

extern s32 gFieldInputLock;
extern s32 gCamLockFlags;
extern s8 gCamLimitsEnabled;
extern CamPad *gFieldPad;

extern void CamPadTurnUpdate(void);
extern void CamScrApplyLimits(void);

void CamUpdate(void) {
    FieldCamera *cam = CamGet();

    do {
        if (gFieldInputLock & 2) {
            CamPadTurnReset();
            break;
        }
        if (!(gCamLockFlags & 2)) {
            CamPadTurnUpdate();
        }
    } while (0);
    CamTiltStep(gFieldPad, cam);
    CamZoomStep(cam);
    CamScrUpdate();
    if (gCamLimitsEnabled != 0 && !(gCamLockFlags & 2)) {
        CamScrApplyLimits();
    }
}
