#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_0010806C[];

void func_01939EA0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 244);
    vC = 0;
    for (; vC < 10; vC = (vC + 1), v8 = (v8 + 16)) {
        if (*(s32 *)v8 <= 0) continue;
        switch (*(s32 *)v8) {
        case 1:
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) + 0.5f);
            if (25.0f <= M(f32, v8, 0xc)) {
                (*(s32 *)v8)++;
                M(s32, v8, 0x4) = ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * -24.0f));
            }
            break;
        case 2:
            if (M(s32, v8, 0x4) >= 0) {
                (*(s32 *)v8)++;
            }
            break;
        case 3:
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) + 0.5f);
            if (!(M(s32, v4, 0xf0) || !(9e+01f <= M(f32, v8, 0xc)))) {
                (*(s32 (**)(s32, s32))D_0010806C)(a0, 0);
                M(s32, v4, 0xf0) = 1;
            }
            if (M(f32, v8, 0xc) >= (((f32)((u32)(M(s32, M(s32, v4, 0x10), 0x4)))) - 1.0f)) {
                M(f32, v8, 0xc) = (((f32)((u32)(M(s32, M(s32, v4, 0x10), 0x4)))) - 1.0f);
                (*(s32 *)v8)++;
            }
            break;
        case 4:
            break;
        }
        M(s32, v8, 0x4)++;
    }
}
