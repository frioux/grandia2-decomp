#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00100404[];
extern u8 D_00100A4C[];
extern u8 D_00108064[];
extern u8 D_00108070[];
extern u8 D_001082F8[];

void func_0190CE10(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    v4 = M(s32, a0, 0x118);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[*(s32 *)(M(s32, a0, 0x11c))]);
    vC = (v4 + 76);
    v10 = 0;
    for (; v10 < 24; v10 = (v10 + 1), vC = (vC + 52)) {
        if (M(s32, vC, 0xc) <= 0) continue;
        switch (M(s32, vC, 0xc)) {
        case 1:
            M(f32, vC, 0x30) = 1.0f;
            M(Block12, vC, 36) = *(Block12 *)vC;
            M(s32, vC, 0x20) = 0;
            M(s32, vC, 0xc)++;
        case 2:
            (*(s32 (**)(s32, s32))D_00100404)(vC, (vC + 16));
            if (M(s32, vC, 0x20) < 12) {
                M(s32, vC, 0x20)++;
            } else {
                (*(s32 (**)(s32, s32))D_00100404)((vC + 36), (vC + 16));
            }
            if (M(f32, vC, 0x4) < -1e+01f) {
                M(s32, vC, 0xc) = 3;
                M(s32, vC, 0x20) = 0;
            } else {
                v18 = *(s32 *)D_001082F8;
                v14 = 0;
                while (v14 < 12) {
                    if (((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v14].a) {
                        if (((*(f32 (**)(f32))D_00100A4C)((((*(f32 *)vC - M(f32, v18, 0x80)) * (*(f32 *)vC - M(f32, v18, 0x80))) + ((M(f32, vC, 0x8) - M(f32, v18, 0x88)) * (M(f32, vC, 0x8) - M(f32, v18, 0x88))))) < M(f32, v18, 0x70))) {
                            if (((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v14].a == 1) {
                                (*(s32 (**)(s32, s32, s32))D_00108064)(v8, v18, (((M(s32, vC, 0x1c)) + 0x8000) & 0xffff));
                                ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v14].a = 2;
                            } else {
                                v1C = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, v8, 0x120)))->e[M(s32, v8, 0x74)]);
                                if (M(s8, v1C, 0x33) > 0) {
                                    (*(s32 (**)(s32, s32, f32, s32))D_00108070)(v18, (((M(s32, vC, 0x1c)) + 0x8000) & 0xffff), 0.0f, ((((M(s8, v1C, 0x32)) + 1) << 8) + 3));
                                } else {
                                    (*(s32 (**)(s32, s32, f32, s32))D_00108070)(v18, (((M(s32, vC, 0x1c)) + 0x8000) & 0xffff), 0.0f, 3);
                                }
                            }
                            M(s32, vC, 0xc) = 3;
                            M(s32, vC, 0x20) = 0;
                        }
                    }
                    v14 = (v14 + 1);
                    v18 = (v18 + 0x254);
                }
            }
            break;
        case 3:
            M(f32, vC, 0x30) = (M(f32, vC, 0x30) - 0.0625f);
            if (M(f32, vC, 0x30) <= 0.0f) {
                M(s32, vC, 0x30) = 0;
                M(s32, vC, 0xc) = 0;
            } else {
                M(s32, vC, 0x20)++;
                if (M(s32, vC, 0x20) < 8) {
                    (*(s32 (**)(s32, s32))D_00100404)((vC + 36), (vC + 16));
                }
            }
            break;
        }
    }
}
