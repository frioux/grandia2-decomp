#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001080FC[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern s32 func_015A08D8();

s32 func_015A0000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    f32 v1C;
    f32 v20;
    f32 v24;
    f32 v28;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(204);
    v4 = M(s32, a0, 0x14);
    vC = (v4 + 48);
    goto L121;
    v18 = 0;
    v14 = *(s32 *)(*(s32 *)D_00108338);
    v8 = *(s32 *)D_001082F8;
    while (v14 > 0) {
        if (v14 & 1) {
            if (!v18) {
                v1C = v20 = M(f32, v8, 0x80);
                v24 = v28 = M(f32, v8, 0x88);
                v18 = (v18 + 1);
            } else {
                if (M(f32, v8, 0x80) < v1C) {
                    v1C = M(f32, v8, 0x80);
                } else if (M(f32, v8, 0x80) > v20) {
                    v20 = M(f32, v8, 0x80);
                }
                if (M(f32, v8, 0x88) < v24) {
                    v24 = M(f32, v8, 0x88);
                } else if (M(f32, v8, 0x88) > v28) {
                    v28 = M(f32, v8, 0x88);
                }
            }
        }
        v14 = (v14 >> 1);
        v8 = (v8 + 0x254);
    }
    M(f32, v4, 0x24) = ((v1C + v20) * 0.5f);
    M(f32, v4, 0x28) = ((v24 + v28) * 0.5f);
    goto L138;
    L121:;
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, M(s32, a0, 0x18), 0x58)]);
    M(f32, v4, 0x24) = M(f32, v8, 0x80);
    M(f32, v4, 0x28) = M(f32, v8, 0x88);
    L138:;
    M(s32, v4, 0x2c) = (((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 16384.0f)) + 0x6000);
    v10 = 0;
    while (v10 < 4) {
        ((struct { u8 pad[24]; struct { f32 a; u8 p[24]; } e[1]; } *)vC)->e[v10].a = 0.3f;
        ((struct { u8 pad[32]; struct { f32 a; u8 p[24]; } e[1]; } *)vC)->e[v10].a = (v10 & 1 ? 0.0f : 1.0f);
        ((struct { u8 pad[36]; struct { f32 a; u8 p[24]; } e[1]; } *)vC)->e[v10].a = (v10 & 2 ? 0.0f : 1.0f);
        ((struct { u8 pad[40]; struct { s32 a; u8 p[24]; } e[1]; } *)vC)->e[v10].a = 0;
        ((struct { u8 pad[44]; struct { s32 a; u8 p[24]; } e[1]; } *)vC)->e[v10].a = 0;
        v10 = (v10 + 1);
    }
    M(s32, vC, 0x84) = 0;
    M(s32, vC, 0x88) = 0;
    M(s32, vC, 0x8c) = ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 65536.0f));
    v14 = 15;
    M(s32, vC, 0x90) = (((*(s32 *)(*(s32 *)D_00108338)) & v14) ? -32 : 32);
    M(s32, vC, 0x94) = 0;
    M(f32, vC, 0x98) = 1.0f;
    return func_015A08D8;
}
