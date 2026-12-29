#include "common.h"
#include "field_camera.h"

extern s32 D_0023AED4;
extern s32 func_00178DD0();
extern void func_00179D58();
extern void func_00212D90();
extern void func_00212F50(CamPad *, FieldCamera *);
extern CamPad *D_00239834;

void CamTiltModeClear(void) {
    D_0023AED4 = 0;
}

void CamPadUpdate(void) {
    FieldCamera *camera;

    camera = CamGet();
    func_00212F50(D_00239834, camera);
    CamPadZoom(D_00239834, camera);
    CamPadTilt(D_00239834, camera);
    func_00179D58();
    if ((D_00239834->held & CAM_PAD_STICK) && (func_00178DD0() == 0)) {
        func_00212D90();
    }
}

extern s32 D_002397F4;
extern s32 D_00249368;
extern s8 D_0023980D;
extern CamPad *gFieldPad;

extern void func_00212D90(void);
extern void func_00213F30(void);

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
        func_00213F30();
    }
}
