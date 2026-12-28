#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080C4[];
extern u8 D_001080D8[];
extern u8 D_0010813C[];
extern u8 D_001081E8[];
extern s32 func_01075680(s32);

void func_010752D8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 204);
    vC = 0;
    for (; vC < 12; vC = (vC + 1), v8 = (v8 + 8)) {
        if (*(s32 *)v8 <= 0) continue;
        (*(s32 (**)(s32, s32, s32))D_001081E8)(((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0, 16);
        switch (*(s32 *)v8) {
        case 1:
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.125f);
            if (1.0f <= M(f32, v8, 0x4)) {
                M(f32, v8, 0x4) = 1.0f;
                (*(s32 *)v8)++;
            }
            break;
        case 2:
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.041666668f);
            if (M(f32, v8, 0x4) <= 0.0f) {
                M(s32, v8, 0x4) = 0;
                *(s32 *)v8 = 0;
            } else if (((M(s32, v4, 0x90) < 12) && (((struct { u8 pad[204]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a <= 0) && (M(f32, v8, 0x4) < 0.75f))) {
                ((struct { u8 pad[208]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a = 0;
                ((struct { u8 pad[204]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a = 1;
                M(s32, v4, 0x90)++;
                func_01075680(a0);
            }
            break;
        }
    }
    if (M(s32, v4, 0x15c) >= 0) {
        if (M(s32, v4, 0x90) < 12) {
            M(f32, v4, 0x160) = (M(f32, v4, 0x160) + 0.125f);
            if (1.0f < M(f32, v4, 0x160)) {
                M(f32, v4, 0x160) = 1.0f;
            }
        } else {
            M(f32, v4, 0x160) = (M(f32, v4, 0x160) - 0.025f);
        }
        if (M(f32, v4, 0x160) <= 0.0f) {
            (*(s32 (**)(f32))D_0010813C)(0.0f);
            (*(s32 (**)(s32))D_001080C4)(M(s32, v4, 0x15c));
            M(s32, v4, 0x15c) = -1;
        } else {
            (*(s32 (**)(s32, f32))D_001080D8)(M(s32, v4, 0x15c), M(f32, v4, 0x160));
            (*(s32 (**)(f32))D_0010813C)(M(f32, v4, 0x160));
        }
    }
}
