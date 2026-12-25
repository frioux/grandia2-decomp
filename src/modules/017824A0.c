#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_00102240[];
extern u8 D_00108090[];
extern s32 func_01782788(s32, s32);

void func_017824A0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = (v4 + 44);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.0078125f);
        if (1.0f < M(f32, v8, 0x4)) {
            M(f32, v8, 0x4) = 1.0f;
        }
        if (M(s32, v8, 0x8) >= 128) {
            (*(s32 *)v8)++;
            M(s32, v8, 0x8) = 0;
        }
        break;
    case 2:
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) + (M(f32, v8, 0x1c) / 352.0f));
        if (M(s32, v8, 0x8) >= 0x160) {
            (*(s32 (**)(s32))D_00102240)(M(s32, v8, 0x34));
            *(s32 *)v8 = 0;
        } else if (M(s32, v8, 0x8) == 224) {
            (*(s32 (**)(s32, s32, u32, s32))D_00108090)(1, 0xffc040, 0xffffffc0, 128);
        }
        break;
    }
    M(s32, v8, 0x20) = ((M(s32, v8, 0x20)) - 128);
    M(f32, v8, 0x24) = (M(f32, v8, 0x24) - 0.015625f);
    if (M(f32, v8, 0x24) <= 0.0f) {
        M(f32, v8, 0x24) = (M(f32, v8, 0x24) + 1.0f);
    }
    M(s32, v8, 0x8)++;
    M(s32, v8, 0x2c)++;
    if (M(s32, v8, 0x2c) >= M(s32, v8, 0x30)) {
        func_01782788(a0, (v8 + 12));
        M(s32, v8, 0x30) = ((s32)(((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 56.0f) + 8.0f));
        M(s32, v8, 0x2c) = 0;
    }
}
