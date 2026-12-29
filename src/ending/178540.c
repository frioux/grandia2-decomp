#include "common.h"

f32 func_0017DF20(f32);

void func_00178540(f32 *in, f32 *out) {
    /* matching quirk: a post-increment and then offsets from it */
    f32 x = *in++;
    f32 z = in[1];
    f32 y = *in;
    f32 length = x * x + z * z;
    f32 scale = func_0017DF20(length);
    f32 angle;

    x *= scale;
    z *= scale;
    (*(f32 (**)(f32))0x101994)(length);
    angle = (*(f32 (**)(f32))0x101904)(-z);
    if (angle < 0.7853981f) {
        *out++ = 0.0f;
        *out++ = y;
        *out = -1.0f;
    } else if (angle < 2.3561945f) {
        if (x < 0.0f) {
            *out = -1.0f;
        } else {
            *out = 1.0f;
        }
        out++;
        *out++ = y;
        *out = 0.0f;
    } else {
        *out++ = 0.0f;
        *out++ = y;
        *out = 1.0f;
    }
}

extern s32 D_0017FA00;
extern s32 D_0017FC24;
extern volatile s32 D_0017FC2C;

void func_0017E078(void);
void func_00178740(void);
void func_00178A30(void);
s32 func_00178CF0(void);

s32 func_00178668(void) {
    s32 done;

    func_0017E078();
    (*(void (**)(s32))0x100958)(0);
    func_00178740();
    D_0017FA00 = 0;
    do {
        D_0017FC2C = 0;
        done = func_00178CF0();
        if ((D_0017FC2C == 0) && (D_0017FC2C == 0)) {
            while (D_0017FC2C == 0) {
            }
        }
        (*(void (**)(void))0x103E04)();
        (*(void (**)(void))0x100AB0)();
    } while (done == 0);
    func_00178A30();
    return D_0017FC24;
}
