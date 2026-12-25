#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_00108064[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern s32 func_01672C28(s32, f32, f32, f32, s32);

void func_016729C8(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    vC = (v4 + 0x794);
    if (*(s32 *)vC <= 0) return;
    switch (*(s32 *)vC) {
    case 1:
        M(s32, vC, 0x4)++;
        if (M(s32, vC, 0x4) >= 56) {
            (*(s32 (**)(s32, s32))D_00108140)(0x615, 0);
            (*(s32 *)vC)++;
        }
        if (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) < ((((f32)(M(s32, vC, 0x4))) / 56.0f) * 0.3f))) {
            func_01672C28(v4, M(f32, vC, 0x8), 0.0f, M(f32, vC, 0x10), 2);
        }
        break;
    case 2:
        M(f32, vC, 0x20) = (M(f32, vC, 0x20) + 0.125f);
        if (1.0f <= M(f32, vC, 0x20)) {
            (*(s32 (**)(s32, s32, s32))D_00108064)(M(s32, a0, 0x18), (((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254) + (*(s32 *)D_001082F8)), ((M(s32, M(s32, a0, 0x18), 0xa8)) + 0x8000));
            M(f32, vC, 0x20) = 1.0f;
            (*(s32 *)vC)++;
        }
        break;
    case 3:
        break;
    }
}
