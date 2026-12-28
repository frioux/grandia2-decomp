#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A4C[];
extern u8 D_001080FC[];
extern u8 D_00108118[];
extern u8 D_001082E4[];
extern u8 D_001082EC[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern s32 func_016D0910();

s32 func_016D0000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    f32 v24;
    f32 v28;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0x5d64);
    v4 = M(s32, a0, 0x14);
    v8 = 0;
    while (v8 < 12) {
        vC = (s32)((u8 *)&((struct { u8 pad[224]; struct { u8 b[0x1b8]; } e[1]; } *)v4)->e[v8]);
        v10 = 0;
        while (v10 < 11) {
            *(s32 *)vC = 0;
            v10 = (v10 + 1);
            vC = (vC + 40);
        }
        v8 = (v8 + 1);
    }
    v10 = (v4 + 0x1580);
    vC = 0;
    while (vC < 0x210) {
        *(s32 *)v10 = 0;
        vC = (vC + 1);
        v10 = (v10 + 32);
    }
    v10 = 1;
    vC = 0;
    while (vC < 12) {
        if (((*(s32 *)(*(s32 *)D_00108338)) & v10)) {
            ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = vC;
        } else {
            ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = -1;
        }
        vC = (vC + 1);
        v10 = (v10 << 1);
    }
    M(s32, v4, 0x5780) = 0;
    if (*(s32 *)(M(s32, a0, 0x18)) < 4) {
        if (M(s32, M(s32, a0, 0x18), 0x48) == 163) {
            v10 = M(s8, ((*(s32 *)(*(s32 *)D_001082E4)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)D_001082E4)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x1);
        } else {
            v10 = M(s8, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)D_001082EC)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x17);
        }
    } else {
        vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, M(s32, a0, 0x18), 0x120)))->e[M(s32, M(s32, a0, 0x18), 0x74)]);
        v10 = M(s8, vC, 0x1e);
    }
    if ((((v10 == 1) || (v10 == 4)) || (v10 == 8))) {
        M(s32, v4, 0x14) = 1;
    } else {
        M(s32, v4, 0x14) = 0;
    }
    v10 = *(s32 *)D_001082F8;
    v14 = v18 = 99999.9f;
    v1C = v20 = v24 = -99999.9f;
    vC = 0;
    while (vC < 12) {
        if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[vC].a >= 0) {
            if (v14 > M(f32, v10, 0x80)) {
                v14 = M(f32, v10, 0x80);
            }
            if (v1C < M(f32, v10, 0x80)) {
                v1C = M(f32, v10, 0x80);
            }
            if (v18 > M(f32, v10, 0x88)) {
                v18 = M(f32, v10, 0x88);
            }
            if (v20 < M(f32, v10, 0x88)) {
                v20 = M(f32, v10, 0x88);
            }
            v28 = (*(f32 (**)(s32))D_00108118)(vC);
            if (v24 < v28) {
                v24 = v28;
            }
        }
        vC = (vC + 1);
        v10 = (v10 + 0x254);
    }
    M(f32, v4, 0x4) = ((v14 + v1C) * 0.5f);
    M(f32, v4, 0x8) = (v24 + 2e+02f);
    M(f32, v4, 0xc) = ((v18 + v20) * 0.5f);
    v10 = *(s32 *)D_001082F8;
    v28 = 0.0f;
    vC = 0;
    while (vC < 12) {
        if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[vC].a >= 0) {
            v24 = (*(f32 (**)(f32))D_00100A4C)((((M(f32, v10, 0x80) - M(f32, v4, 0x4)) * (M(f32, v10, 0x80) - M(f32, v4, 0x4))) + ((M(f32, v10, 0x88) - M(f32, v4, 0xc)) * (M(f32, v10, 0x88) - M(f32, v4, 0xc)))));
            if (v24 > v28) {
                v28 = v24;
            }
        }
        vC = (vC + 1);
        v10 = (v10 + 0x254);
    }
    M(f32, v4, 0x10) = v28;
    return func_016D0910;
}
