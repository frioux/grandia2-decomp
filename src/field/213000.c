#include "common.h"
#include "field_camera.h"

extern f32 gCamTurnSpeed;

void CamTurnSpeedSet(f32 value) {
    gCamTurnSpeed = value;
}

f32 CamTurnSpeedGet(void) {
    return gCamTurnSpeed;
}

extern f32 gCamTurnPressureL;
extern f32 gCamTurnPressureR;
extern f32 CamEdgeFade(void);
extern s32 __fixunssfsi(f32);
extern f32 PadPressureRatio(s32);

void CamPadTurn(CamPad *pad, FieldCamera *cam) {
    f32 angle;
    f32 limit;
    f32 speed;
    f32 t;
    f32 decay = 0.8f;
    angle = (cam->yaw * 360.0) / 65536.0;
    limit = CamEdgeFade();
    speed = gCamTurnSpeed * limit;
    if ((gCamTurnPressureR * decay) > ((f32) pad->pressureR)) {
        t = PadPressureRatio(__fixunssfsi(gCamTurnPressureR));
        angle += (t * t) * speed;
        gCamTurnPressureR *= decay;
        if (gCamTurnPressureR < 10.0f) {
            gCamTurnPressureR = 0.0f;
        }
    } else
        if (pad->pressureR > 20) {
        t = PadPressureRatio(pad->pressureR - 20);
        angle += (t * t) * speed;
        gCamTurnPressureR = pad->pressureR;
    }
    if (((f32) pad->pressureL) < (gCamTurnPressureL * decay)) {
        t = PadPressureRatio(__fixunssfsi(gCamTurnPressureL));
        angle -= (t * t) * speed;
        gCamTurnPressureL *= decay;
        if (gCamTurnPressureL < 10.0f) {
            gCamTurnPressureL = 0.0f;
        }
    } else
        if (pad->pressureL > 20) {
        t = PadPressureRatio(pad->pressureL - 20);
        angle -= (t * t) * speed;
        gCamTurnPressureL = pad->pressureL;
    }
    cam->yaw = (angle * 65536.0) / 360.0;
}
