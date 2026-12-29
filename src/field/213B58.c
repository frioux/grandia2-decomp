#include "common.h"
#include "field_camera.h"

extern s32 D_0023AED4;
extern s32 DebugGetMode();
extern void DebugMoveLeaderHeight();
extern void func_00212D90();
extern void func_00212F50(CamPad *, FieldCamera *);
extern CamPad *gFieldPad;

void CamTiltModeClear(void) {
    D_0023AED4 = 0;
}

void CamPadUpdate(void) {
    FieldCamera *camera;

    camera = CamGet();
    func_00212F50(gFieldPad, camera);
    CamPadZoom(gFieldPad, camera);
    CamPadTilt(gFieldPad, camera);
    DebugMoveLeaderHeight();
    if ((gFieldPad->held & CAM_PAD_STICK) && (DebugGetMode() == 0)) {
        func_00212D90();
    }
}

extern s32 D_002397F4;
extern s32 D_00249368;
extern s8 D_0023980D;
extern CamPad *gFieldPad;

extern void func_00212D90(void);
extern void CamScrApplyLimits(void);

void CamUpdate(void) {
    FieldCamera *cam = CamGet();

    do {
        if (D_002397F4 & 2) {
            CamPadTurnReset();
            break;
        }
        if (!(D_00249368 & 2)) {
            func_00212D90();
        }
    } while (0);
    CamTiltStep(gFieldPad, cam);
    CamZoomStep(cam);
    CamScrUpdate();
    if (D_0023980D != 0 && !(D_00249368 & 2)) {
        CamScrApplyLimits();
    }
}
