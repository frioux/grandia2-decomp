#include "common.h"
#include "field_camera.h"

extern f32 D_0023AEF8;

void func_00213000(f32 value) {
    D_0023AEF8 = value;
}

f32 func_00213010(void) {
    return D_0023AEF8;
}

extern f32 D_0024930C;
extern f32 D_00249310;
extern f32 func_00214108(void);
extern s32 func_002361E0(f32);
extern f32 PadPressureRatio(s32);

void CamPadTurn(CamPad *pad, FieldCamera *cam) {
    f32 angle;
    f32 limit;
    f32 speed;
    f32 t;
    f32 decay = 0.8f;
    angle = (cam->yaw * 360.0) / 65536.0;
    limit = func_00214108();
    speed = D_0023AEF8 * limit;
    if ((D_00249310 * decay) > ((f32) pad->pressureR)) {
        t = PadPressureRatio(func_002361E0(D_00249310));
        angle += (t * t) * speed;
        D_00249310 *= decay;
        if (D_00249310 < 10.0f) {
            D_00249310 = 0.0f;
        }
    } else
        if (pad->pressureR > 20) {
        t = PadPressureRatio(pad->pressureR - 20);
        angle += (t * t) * speed;
        D_00249310 = pad->pressureR;
    }
    if (((f32) pad->pressureL) < (D_0024930C * decay)) {
        t = PadPressureRatio(func_002361E0(D_0024930C));
        angle -= (t * t) * speed;
        D_0024930C *= decay;
        if (D_0024930C < 10.0f) {
            D_0024930C = 0.0f;
        }
    } else
        if (pad->pressureL > 20) {
        t = PadPressureRatio(pad->pressureL - 20);
        angle -= (t * t) * speed;
        D_0024930C = pad->pressureL;
    }
    cam->yaw = (angle * 65536.0) / 360.0;
}
