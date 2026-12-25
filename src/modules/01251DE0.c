#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00102240[];
extern u8 D_00108140[];

void func_01251DE0(s32 a0, s32 a1) {
    s32 v8;
    v8 = (a1 + 64);
    switch (*(s32 *)v8) {
    case 0:
        break;
    case 1:
        M(s32, v8, 0x8) = 0;
        M(s32, v8, 0x4) = 82;
        (*(s32 *)v8)++;
        break;
    case 2:
        M(s32, v8, 0x4)--;
        if (!(M(s32, v8, 0x4))) {
            (*(s32 *)v8)++;
        }
        break;
    case 3:
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.015625f);
        if (1.0f <= M(f32, v8, 0x8)) {
            M(f32, v8, 0x8) = 1.0f;
            (*(s32 *)v8)++;
        }
        break;
    case 4:
        break;
    case 5:
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.25f);
        if (M(f32, v8, 0x8) <= 0.0f) {
            (*(s32 *)v8)++;
        }
        break;
    }
    if (M(s32, a0, 0x4c) == 62) {
        M(s32, a1, 0x3c) = (*(s32 (**)(s32, s32))D_00108140)(0x591, 0);
        return;
    }
    if (M(s32, a0, 0x4c) == 92) {
        if (M(s32, a1, 0x3c) != -1) {
            (*(s32 (**)(s32))D_00102240)(M(s32, a1, 0x3c));
        }
        return;
    }
    if (((M(s32, a0, 0x4c) >= 122) && (M(s32, a0, 0x4c) < 220))) {
        if (!((M(s32, a0, 0x4c)) % 5)) {
            (*(s32 (**)(s32, s32))D_00108140)(0x5a8, (a0 + 128));
        }
        return;
    }
    if (M(s32, a0, 0x4c) == 220) {
        (*(s32 (**)(s32, s32))D_00108140)(0x594, 0);
    }
}
