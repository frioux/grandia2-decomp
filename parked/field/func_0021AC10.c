/* score 60 - same size, a few registers or instructions in another order */
#include "common.h"

extern f32 D_00249480[4];
extern s32 D_00239E0C;
extern u8 *D_0023AF50;
extern void func_002148A8(f32 *, f32 *);
extern void func_00214658(f32 *);
extern void func_002146B0(s32, s32, s32);
extern void func_002146B8(u8 *);

void func_0021AC10(s32 flat) {
    f32 *v = D_00249480;
    f32 x;
    f32 y;
    f32 z;
    s32 yaw;
    s32 pitch;

    (*(s32 (**)(void))0x10087C)();
    D_00249480[0] = 0.0f;
    v[3] = 1.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    func_002148A8(v, v);
    (*(void (**)(s32))0x100A98)(0);
    func_00214658(v);
    x = D_00249480[0];
    y = v[1];
    z = v[2];
    func_002146B0(0x8000, 0, 0);
    if (flat != 0) {
        yaw = (*(f32 (**)(f32))0x101908)(-x / (*(f32 (**)(f32))0x101994)(x * x + z * z)) * 65536.0 / 6.283184;
        func_002146B0(D_00239E0C, 0, 0);
        func_002146B0(0, yaw, 0);
    } else {
        yaw = (*(f32 (**)(f32))0x101908)(-x / (*(f32 (**)(f32))0x101994)(x * x + z * z)) * 65536.0 / 6.283184;
        pitch = (*(f32 (**)(f32))0x101908)(y / (*(f32 (**)(f32))0x101994)(x * x + y * y + z * z)) * 65536.0 / 6.283184;
        func_002146B0(-pitch, 0, 0);
        func_002146B0(0, yaw, 0);
    }
    func_002146B8(D_0023AF50 + 0x24);
}
