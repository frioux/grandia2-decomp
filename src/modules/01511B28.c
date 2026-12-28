#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001009F4[];
extern u8 D_00108150[];
extern u8 D_01513318[];
extern u8 D_01513338[];

void func_01511B28(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    v4 = 0;
    while (v4 < 12) {
        if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)a0)->e[v4].a >= 0) {
            vC = (s32)((u8 *)&((struct { u8 pad[224]; struct { u8 b[0x140]; } e[1]; } *)a0)->e[v4]);
            v8 = 0;
            while (v8 < 8) {
                if (((*(s32 *)vC <= 0) || (M(f32, vC, 0xc) <= 0.0f))) {
                } else if (*(s32 *)vC == 1) {
                    v10.w = 0xffffffff;
                    v10.sb[3] = ((s32)(M(f32, vC, 0xc) * 255.0f));
                    (*(s32 (**)(s32, s32))D_001009F4)(2, v10.w);
                    v20[0] = v20[1] = 1.25f;
                    *(s32 *)&v20[2] = 0;
                    *(s32 *)&v20[3] = 0;
                    (*(s32 (**)(s32, s32, f32, f32, f32, f32))D_00108150)(((u8 *)v20), D_01513318, M(f32, vC, 0x10), M(f32, vC, 0x14), M(f32, vC, 0x18), 0.0f);
                } else {
                    v10.w = 0xffffffff;
                    v10.sb[3] = ((s32)(M(f32, vC, 0xc) * 96.0f));
                    (*(s32 (**)(s32, s32))D_001009F4)(1, v10.w);
                    v20[0] = v20[1] = (M(f32, vC, 0x8) * 2.0f);
                    *(s32 *)&v20[2] = M(s32, vC, 0x20);
                    *(s32 *)&v20[3] = 4;
                    (*(s32 (**)(s32, s32, f32, f32, f32, f32))D_00108150)(((u8 *)v20), D_01513338, M(f32, vC, 0x10), M(f32, vC, 0x14), M(f32, vC, 0x18), 0.29411763f);
                }
                v8 = (v8 + 1);
                vC = (vC + 40);
            }
        }
        v4 = (v4 + 1);
    }
}
