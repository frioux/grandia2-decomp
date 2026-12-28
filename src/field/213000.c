#include "common.h"

extern f32 D_0023AEF8;

void func_00213000(f32 value) {
    D_0023AEF8 = value;
}

f32 func_00213010(void) {
    return D_0023AEF8;
}

typedef struct  {
    u8 pad0[0x18];
    u16 left;
    u16 right;
} S213020Pad;
typedef struct  {
    u8 pad0[0x58];
    s32 heading;
} S213020Cam;
extern f32 D_0024930C;
extern f32 D_00249310;
extern f32 func_00214108(void);
extern s32 func_002361E0(f32);
extern f32 func_00212FB8(s32);

void func_00213020(S213020Pad *pad, S213020Cam *cam) {
    f32 angle;
    f32 limit;
    f32 speed;
    f32 t;
    f32 decay = 0.8f;
    angle = (cam->heading * 360.0) / 65536.0;
    limit = func_00214108();
    speed = D_0023AEF8 * limit;
    if ((D_00249310 * decay) > ((f32) pad->right)) {
        t = func_00212FB8(func_002361E0(D_00249310));
        angle += (t * t) * speed;
        D_00249310 *= decay;
        if (D_00249310 < 10.0f) {
            D_00249310 = 0.0f;
        }
    } else
        if (pad->right > 20) {
        t = func_00212FB8(pad->right - 20);
        angle += (t * t) * speed;
        D_00249310 = pad->right;
    }
    if (((f32) pad->left) < (D_0024930C * decay)) {
        t = func_00212FB8(func_002361E0(D_0024930C));
        angle -= (t * t) * speed;
        D_0024930C *= decay;
        if (D_0024930C < 10.0f) {
            D_0024930C = 0.0f;
        }
    } else
        if (pad->left > 20) {
        t = func_00212FB8(pad->left - 20);
        angle -= (t * t) * speed;
        D_0024930C = pad->left;
    }
    cam->heading = (angle * 65536.0) / 360.0;
}
