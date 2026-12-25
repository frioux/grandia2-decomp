/* Parked: score 150, order of the stores at the end. */
#include "common.h"

typedef struct {
    u8 pad0[0x34];
    f32 x;
    f32 y;
    f32 z;
    u8 pad40[0xC];
    s32 pitch;
    s32 yaw;
    s32 unk54;
    f32 distance;
} Camera127610;

typedef struct {
    u8 pad0[8];
    s32 step;
} Shot127610;

extern void func_00126F88(f32 *, f32 *, s32);
extern f32 func_001271C0(s32 *, f32, f32);

void func_00127610(Camera127610 *camera, Shot127610 *shot) {
    f32 x;
    f32 z;
    f32 far;
    s32 pitch;
    s32 yaw;

    if (shot->step == 0) {
        shot->step = 1;
        func_00126F88(&x, &z, 0);
        far = func_001271C0(NULL, x, z);
        camera->distance = far + 320.0f;
        pitch = 0x2E00 - (s32)(z / 150.0f * 2048.0f);
        if (pitch < 0x2600) {
            pitch = 0x2600;
        } else if (pitch > 0x3600) {
            pitch = 0x3600;
        }
        yaw = 0x8000 - (s32)(x / 150.0f * 4096.0f);
        if (yaw < 0x7000) {
            yaw = 0x7000;
        } else if (yaw > 0x9000) {
            yaw = 0x9000;
        }
//P
        camera->pitch = pitch;
        camera->yaw = yaw;
        camera->x = x;
        camera->y = 100.0f;
        camera->z = z;
//E
        camera->unk54 = 0;
    }
}
