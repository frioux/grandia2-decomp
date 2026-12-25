#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080C4[];
extern u8 D_001080D8[];
extern u8 D_0010813C[];
extern u8 D_00108140[];
extern u8 D_001081E8[];
extern s32 func_013520A8(s32);

void func_01351CC8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 72);
    vC = 0;
    for (; vC < 5; vC = (vC + 1), v8 = (v8 + 8)) {
        if (*(s32 *)v8 <= 0) continue;
        (*(s32 (**)(s32, s32, s32))D_001081E8)(((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0, 32);
        switch (*(s32 *)v8) {
        case 1:
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.25f);
            if (1.0f <= M(f32, v8, 0x4)) {
                M(f32, v8, 0x4) = 1.0f;
                (*(s32 *)v8)++;
            }
            break;
        case 2:
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.0625f);
            if (M(f32, v8, 0x4) <= 0.0f) {
                M(s32, v8, 0x4) = 0;
                *(s32 *)v8 = 0;
            } else if (!((!(M(s32, v4, 0x44) < 5) || (((struct { u8 pad[72]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a > 0)) || !(M(f32, v8, 0x4) < 0.5625f))) {
                ((struct { u8 pad[76]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a = 0;
                ((struct { u8 pad[72]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a = 1;
                M(s32, v4, 0x44)++;
                func_013520A8(a0);
                v10[0] = M(f32, v4, 0x3c);
                *(s32 *)&v10[1] = 0;
                v10[2] = M(f32, v4, 0x40);
                (*(s32 (**)(s32, s32))D_00108140)(0x5fb, ((u8 *)v10));
            }
            break;
        }
    }
    if (M(s32, v4, 0xac) >= 0) {
        if (M(s32, v4, 0x44) < 5) {
            M(f32, v4, 0xb0) = (M(f32, v4, 0xb0) + 0.125f);
            if (1.0f < M(f32, v4, 0xb0)) {
                M(f32, v4, 0xb0) = 1.0f;
            }
        } else {
            M(f32, v4, 0xb0) = (M(f32, v4, 0xb0) - 0.05f);
        }
        if (M(f32, v4, 0xb0) <= 0.0f) {
            (*(s32 (**)(f32))D_0010813C)(0.0f);
            (*(s32 (**)(s32))D_001080C4)(M(s32, v4, 0xac));
            M(s32, v4, 0xac) = -1;
        } else {
            (*(s32 (**)(s32, f32))D_001080D8)(M(s32, v4, 0xac), M(f32, v4, 0xb0));
            (*(s32 (**)(f32))D_0010813C)(M(f32, v4, 0xb0));
        }
    }
}
