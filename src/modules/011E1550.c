#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00100404[];
extern u8 D_00100A4C[];
extern u8 D_00108064[];
extern u8 D_00108070[];
extern u8 D_001082F8[];

void func_011E1550(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 80);
    vC = 0;
    while (vC < 11) {
        switch (M(s32, v8, 0xc)) {
        case 0:
            break;
        case 1:
            M(f32, v8, 0x30) = 1.0f;
            M(Block12, v8, 36) = *(Block12 *)v8;
            M(s32, v8, 0x20) = 0;
            M(s32, v8, 0xc)++;
        case 2:
            (*(s32 (**)(s32, s32))D_00100404)(v8, (v8 + 16));
            if (M(s32, v8, 0x20) < 8) {
                M(s32, v8, 0x20)++;
            } else {
                (*(s32 (**)(s32, s32))D_00100404)((v8 + 36), (v8 + 16));
            }
            if (M(f32, v8, 0x4) < -1e+01f) {
                M(s32, v8, 0xc) = 3;
                M(s32, v8, 0x20) = 0;
            } else {
                v14 = *(s32 *)D_001082F8;
                v10 = 0;
                while (v10 < 12) {
                    if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[v10].a) {
                        if (((*(f32 (**)(f32))D_00100A4C)((((*(f32 *)v8 - M(f32, v14, 0x80)) * (*(f32 *)v8 - M(f32, v14, 0x80))) + ((M(f32, v8, 0x8) - M(f32, v14, 0x88)) * (M(f32, v8, 0x8) - M(f32, v14, 0x88))))) < M(f32, v14, 0x70))) {
                            if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[v10].a == 1) {
                                (*(s32 (**)(s32, s32, s32))D_00108064)(a0, v14, (((M(s32, v8, 0x1c)) + 0x8000) & 0xffff));
                                ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 2;
                            } else {
                                v18 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
                                if (M(s8, v18, 0x33) > 0) {
                                    (*(s32 (**)(s32, s32, f32, s32))D_00108070)(v14, (((M(s32, v8, 0x1c)) + 0x8000) & 0xffff), 0.0f, ((((M(s8, v18, 0x32)) + 1) << 8) + 3));
                                } else {
                                    (*(s32 (**)(s32, s32, f32, s32))D_00108070)(v14, (((M(s32, v8, 0x1c)) + 0x8000) & 0xffff), 0.0f, 3);
                                }
                            }
                            M(s32, v8, 0xc) = 3;
                            M(s32, v8, 0x20) = 0;
                        }
                    }
                    v10 = (v10 + 1);
                    v14 = (v14 + 0x254);
                }
            }
            break;
        case 3:
            M(f32, v8, 0x30) = (M(f32, v8, 0x30) - 0.0625f);
            if (M(f32, v8, 0x30) <= 0.0f) {
                M(s32, v8, 0x30) = 0;
                M(s32, v8, 0xc) = 0;
            } else {
                M(s32, v8, 0x20)++;
                if (M(s32, v8, 0x20) < 8) {
                    (*(s32 (**)(s32, s32))D_00100404)((v8 + 36), (v8 + 16));
                }
            }
            break;
        }
        vC = (vC + 1);
        v8 = (v8 + 52);
    }
}
