#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001080C4[];
extern u8 D_001080D8[];
extern u8 D_001081E8[];
extern u8 D_0010822C[];
extern s32 func_0193D210(s32);

void func_0193C4D8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x68) <= 0) return;
    v8 = (v4 + 124);
    vC = 0;
    for (; vC < 10; vC = (vC + 1), v8 = (v8 + 8)) {
        if (*(s32 *)v8 <= 0) continue;
        switch (*(s32 *)v8) {
        case 1:
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.020833334f);
            if (1.0f <= M(f32, v8, 0x4)) {
                M(f32, v8, 0x4) = 1.0f;
                (*(s32 *)v8)++;
            }
            if (!((!(M(s32, v4, 0x68) < 10) || (((struct { u8 pad[124]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a > 0)) || !(0.5f <= M(f32, v8, 0x4)))) {
                ((struct { u8 pad[128]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a = 0;
                ((struct { u8 pad[124]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[(vC + 1)].a = 1;
                M(s32, v4, 0x68)++;
                if (M(s32, v4, 0x68) == 6) {
                    (*(s32 (**)(s32, s32))D_0010822C)(0x725, 0);
                    M(s32, v4, 0x74) = 1;
                    M(s32, v4, 0x78) = 0;
                }
            }
            break;
        case 2:
            break;
        }
    }
    if (M(s32, v4, 0x74) < 2) {
        M(f32, v4, 0x70) = (M(f32, v4, 0x70) + 0.00390625f);
        if (1.0f < M(f32, v4, 0x70)) {
            M(f32, v4, 0x70) = 1.0f;
        }
        (*(s32 (**)(s32, f32))D_001080D8)(M(s32, v4, 0x6c), M(f32, v4, 0x70));
    }
    if (M(s32, v4, 0x74) > 0) {
        switch (M(s32, v4, 0x74)) {
        case 1:
            M(f32, v4, 0x78) = (M(f32, v4, 0x78) + 0.0052083335f);
            if (1.0f <= M(f32, v4, 0x78)) {
                M(f32, v4, 0x78) = 1.0f;
                M(s32, v4, 0x74)++;
            }
            break;
        case 2:
            break;
        case 3:
            M(f32, v4, 0x78) = (M(f32, v4, 0x78) - 0.010416667f);
            if (M(f32, v4, 0x78) <= 0.0f) {
                M(s32, v4, 0x78) = 0;
                M(s32, v4, 0x74) = 0;
                (*(s32 (**)(s32))D_001080C4)(M(s32, v4, 0x6c));
                M(s32, v4, 0x6c) = -1;
            } else {
                (*(s32 (**)(s32, f32))D_001080D8)(M(s32, v4, 0x6c), M(f32, v4, 0x78));
            }
            vC = (v4 + 124);
            v8 = 0;
            while (v8 < 10) {
                M(f32, vC, 0x4) = M(f32, v4, 0x78);
                v8 = (v8 + 1);
                vC = (vC + 8);
            }
            break;
        }
        (*(s32 (**)(s32, s32, s32))D_001081E8)(M(s32, v4, 0xc), 0, 4);
    }
    if (!(((M(s32, v4, 0x68) <= 0) || !(0.0f < M(f32, v4, 0x80))) || !(M(s32, v4, 0x74) < 3))) {
        v10 = (((f32)(M(s32, v4, 0x68))) * 0.33f);
        for (; 0.0f < v10; v10 = (v10 - 1.0f)) {
            if (!(1.0f <= v10)) {
                if (!((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) < v10)) continue;
            }
            func_0193D210(a0);
        }
    }
}
