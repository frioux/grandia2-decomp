#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00101970[];
extern u8 D_00108114[];
extern u8 D_001082E4[];
extern u8 D_001082EC[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern u8 D_016F40A0[];
extern u8 D_016F40E0[];

void func_016F0068(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    if (*(s32 *)(M(s32, a0, 0x18)) < 4) {
        if (M(s32, M(s32, a0, 0x18), 0x48) == 163) {
            v8 = M(s8, ((*(s32 *)(*(s32 *)D_001082E4)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)D_001082E4)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x1);
        } else {
            v8 = M(s8, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)D_001082EC)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x17);
        }
    } else {
        vC = M(s32, M(s32, a0, 0x18), 0x120);
        v8 = M(s8, (({ register s32 b = vC; b; }) + ({ (M(s32, M(s32, a0, 0x18), 0x74)) * 60; })), 0xfa);
    }
    M(s32, a1, 0x96f8) = *(s32 *)((u8 *)&((struct { u8 b[4]; } *)D_016F40A0)[v8]);
    M(s32, a1, 0x96fc) = *(s32 *)((u8 *)&((struct { u8 b[4]; } *)D_016F40E0)[v8]);
    M(s32, a1, 0x96f4) = 0;
    vC = *(s32 *)D_001082F8;
    v10 = *(s32 *)(*(s32 *)D_00108338);
    while (v10) {
        if (v10 & 1) {
            ((struct { u8 pad[0x96c4]; struct { s32 a; } e[1]; } *)a1)->e[M(s32, a1, 0x96f4)].a = vC;
            M(s32, a1, 0x96f4)++;
        }
        v10 = ((u32)v10 >> 1);
        vC = (vC + 0x254);
    }
    v10 = (a1 + 52);
    vC = (s32)((u8 *)&((struct { u8 pad[52]; struct { u8 b[0xc8c]; } e[1]; } *)a1)->e[M(s32, a1, 0x96f4)]);
    v8 = 0;
    while ((u32)v10 < vC) {
        *(s32 *)v10 = 1;
        M(s32, v10, 0x8) = *(s32 *)(((struct { u8 pad[0x96c4]; struct { s32 a; } e[1]; } *)a1)->e[v8].a);
        if (M(s32, v10, 0x8) == M(s32, M(s32, a0, 0x18), 0x58)) {
            M(s32, v10, 0x4) = 0;
        } else {
            M(s32, v10, 0x4) = ((s32)((((f32)(M(s32, a1, 0x96f4))) * 1e+01f) * (((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f)));
        }
        M(Block12, v10, 12) = *(Block12 *)(*(s32 (**)(s32, s32))D_00108114)(M(s32, v10, 0x8), 1);
        M(s32, v10, 0x18) = ((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 65536.0f));
        M(s32, v10, 0x1c) = ((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 255.0f));
        M(s32, v10, 0x20) = 0;
        M(s32, v10, 0x24) = 0;
        M(s32, v10, 0x28) = 0;
        v1C = (v10 + 44);
        *(f32 *)v1C = M(f32, v10, 0xc);
        M(f32, v1C, 0x8) = (M(f32, v10, 0x14) + 282.8427f);
        M(f32, v1C, 0x4) = 0.3f;
        M(s32, v1C, 0xc) = 0;
        M(f32, v1C, 0x10) = 1.0f;
        M(s32, v1C, 0x14) = 0xffffff;
        v1C = (v1C + 24);
        *(f32 *)v1C = (M(f32, v10, 0xc) + 282.8427f);
        M(f32, v1C, 0x8) = M(f32, v10, 0x14);
        M(f32, v1C, 0x4) = 0.3f;
        M(f32, v1C, 0xc) = 1.0f;
        M(f32, v1C, 0x10) = 1.0f;
        M(s32, v1C, 0x14) = 0xffffff;
        v1C = (v1C + 24);
        *(f32 *)v1C = (M(f32, v10, 0xc) - 282.8427f);
        M(f32, v1C, 0x8) = M(f32, v10, 0x14);
        M(f32, v1C, 0x4) = 0.3f;
        M(s32, v1C, 0xc) = 0;
        M(s32, v1C, 0x10) = 0;
        M(s32, v1C, 0x14) = 0xffffff;
        v1C = (v1C + 24);
        *(f32 *)v1C = M(f32, v10, 0xc);
        M(f32, v1C, 0x8) = (M(f32, v10, 0x14) - 282.8427f);
        M(f32, v1C, 0x4) = 0.3f;
        M(f32, v1C, 0xc) = 1.0f;
        M(s32, v1C, 0x10) = 0;
        M(s32, v1C, 0x14) = 0xffffff;
        v14 = (v10 + 140);
        v18 = (v10 + 0xc8c);
        while ((u32)v14 < v18) {
            *(s32 *)v14 = 0;
            v14 = (v14 + 48);
        }
        v10 = (v10 + 0xc8c);
        v8 = (v8 + 1);
    }
    M(s32, a1, 0x9700) = 0;
    M(s16, a1, 0x9704) = M(s16, a1, 0x9706) = 45;
    M(s16, a1, 0x9708) = M(s16, a1, 0x970a) = ((M(s16, a1, 0x9704)) >> 1);
    M(s16, a1, 0x970c) = M(s16, a1, 0x970e) = 0;
    M(s16, a1, 0x9710) = M(s16, a1, 0x9712) = 255;
    M(s16, a1, 0x9714) = 0;
    M(s16, a1, 0x9716) = 0;
}
