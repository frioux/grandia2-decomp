#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern s32 func_01A02198(s32);

void func_01A02030(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 92);
    if (*(f32 *)v8 <= 0.0f) {
        return;
    }
    *(f32 *)v8 = (*(f32 *)v8 + 0.0078125f);
    if (1.0f <= *(f32 *)v8) {
        *(f32 *)v8 = 1.0f;
    }
    M(f32, v8, 0x4) = (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 0.3f) + 0.7f);
    if (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) <= (*(f32 *)v8 + 0.3f))) {
        func_01A02198(a0);
    }
}
