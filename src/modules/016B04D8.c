#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 gItemsPtr[];
extern u8 gPartyMovesPtr[];
extern u8 btlUnitsPtr[];

void func_016B04D8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    f32 v18;
    s32 v1C;
    *(s32 *)a1 = 0;
    M(f32, a1, 0xc4) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x80);
    M(f32, a1, 0xc8) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x88);
    if (*(s32 *)(M(s32, a0, 0x18)) < 4) {
        if (M(s32, M(s32, a0, 0x18), 0x48) == 163) {
            v18 = ((f32)(M(s16, ((*(s32 *)(*(s32 *)gItemsPtr)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)gItemsPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x4)));
        } else {
            v18 = ((f32)(M(s16, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)gPartyMovesPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x1c)));
        }
    } else {
        v1C = M(s32, M(s32, a0, 0x18), 0x120);
        v18 = ((f32)(((struct { u8 pad[0x100]; struct { s16 a; u8 p[58]; } e[1]; } *)v1C)->e[M(s32, M(s32, a0, 0x18), 0x74)].a));
    }
    M(f32, a1, 0xcc) = ((v18 - 6e+01f) - 15.0f);
    M(f32, a1, 0xd4) = M(f32, a1, 0xcc);
    M(s32, a1, 0xd0) = 0;
    M(s32, a1, 0xd8) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
    M(s32, a1, 0xdc) = 54;
    M(s32, a1, 0xe0) = M(s32, a1, 0xd8);
    M(s32, a1, 0xe4) = 54;
    M(s32, a1, 0xe8) = 0;
    M(s32, a1, 0xec) = 0;
    M(s32, a1, 0xf0) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
    M(s32, a1, 0xf4) = 0x222;
    M(f32, a1, 0x94) = 6e+01f;
    M(f32, a1, 0xa0) = -6e+01f;
    M(f32, a1, 0xac) = 6e+01f;
    M(f32, a1, 0xb8) = -6e+01f;
    M(s32, a1, 0x98) = 0;
    M(s32, a1, 0xa4) = 0;
    M(s32, a1, 0xb0) = 0;
    M(s32, a1, 0xbc) = 0;
    M(f32, a1, 0x9c) = -6e+01f;
    M(f32, a1, 0xa8) = -6e+01f;
    M(f32, a1, 0xb4) = 6e+01f;
    M(f32, a1, 0xc0) = 6e+01f;
    v14 = 0;
    vC = (a1 + 248);
    v10 = (a1 + 0x8d8);
    while (v14 < 12) {
        v8 = vC;
        M(s32, v8, 0xc) = 0;
        M(s32, v8, 0x10) = 0;
        v8 = (v8 + 28);
        M(s32, v8, 0xc) = 0;
        M(f32, v8, 0x10) = 1.0f;
        v8 = (v8 + 28);
        M(f32, v8, 0xc) = 1.0f;
        M(s32, v8, 0x10) = 0;
        v8 = (v8 + 28);
        M(f32, v8, 0xc) = 1.0f;
        M(f32, v8, 0x10) = 1.0f;
        v8 = v10;
        M(s32, v8, 0xc) = 0;
        M(s32, v8, 0x10) = 0;
        v8 = (v8 + 28);
        M(s32, v8, 0xc) = 0;
        M(f32, v8, 0x10) = 1.0f;
        v8 = (v8 + 28);
        M(f32, v8, 0xc) = 1.0f;
        M(s32, v8, 0x10) = 0;
        v8 = (v8 + 28);
        M(f32, v8, 0xc) = 1.0f;
        M(f32, v8, 0x10) = 1.0f;
        M(s32, vC, 0x70) = M(s32, v10, 0x70) = 0;
        M(s32, vC, 0x74) = M(s32, v10, 0x74) = 0;
        M(s32, vC, 0x78) = M(s32, v10, 0x78) = 0;
        M(s32, vC, 0x7c) = M(s32, v10, 0x7c) = 0;
        M(s32, vC, 0x80) = M(s32, v10, 0x80) = 0;
        M(s32, vC, 0x84) = M(s32, v10, 0x84) = (v14 % 6);
        M(s32, vC, 0x88) = M(s32, v10, 0x88) = ((v14 * 0x10000) / 12);
        M(f32, vC, 0x8c) = M(f32, v10, 0x8c) = M(f32, a1, 0xcc);
        M(f32, vC, 0x90) = M(f32, v10, 0x90) = 0.0f;
        M(f32, vC, 0x94) = M(f32, v10, 0x94) = 0.0f;
        M(s32, vC, 0x98) = M(s32, v10, 0x98) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
        M(s32, vC, 0x9c) = M(s32, v10, 0x9c) = ((0x10000 / (s32)(((((f32)syRand()) / 32768.0f) * 1.2e+02f) + 1.2e+02f)) * (((((f32)syRand()) / 32768.0f) < 0.5f) ? 1 : -1));
        M(s32, vC, 0xa0) = M(s32, v10, 0xa0) = 0;
        M(s32, vC, 0xa4) = M(s32, v10, 0xa4) = ((0x10000 / (s32)(((((f32)syRand()) / 32768.0f) * 1.2e+02f) + 1.2e+02f)) * (((((f32)syRand()) / 32768.0f) < 0.5f) ? 1 : -1));
        v14 = (v14 + 1);
        vC = (vC + 168);
        v10 = (v10 + 168);
    }
    v14 = 0;
    vC = (a1 + 248);
    while (v14 < 12) {
        M(s32, vC, 0x80) = ((M(s32, vC, 0x80)) | 1);
        v14 = (v14 + 1);
        vC = (vC + 168);
    }
    v14 = 0;
    while (v14 < 12) {
        ((struct { u8 pad[0x178]; struct { s32 a; u8 p[164]; } e[1]; } *)a1)->e[(v14 + 5)].a = ((((struct { u8 pad[0x178]; struct { s32 a; u8 p[164]; } e[1]; } *)a1)->e[(v14 + 5)].a) | 2);
        ((struct { u8 pad[0x958]; struct { s32 a; u8 p[164]; } e[1]; } *)a1)->e[(v14 + 5)].a = ((((struct { u8 pad[0x958]; struct { s32 a; u8 p[164]; } e[1]; } *)a1)->e[(v14 + 5)].a) | 2);
        v14 = (v14 + 6);
    }
    v8 = (a1 + 0x10b8);
    M(f32, v8, 0x4) = 0.05f;
    M(s32, v8, 0xc) = 0;
    M(f32, v8, 0x10) = 1.0f;
    v8 = (v8 + 28);
    M(f32, v8, 0x4) = 0.05f;
    M(f32, v8, 0xc) = 1.0f;
    M(f32, v8, 0x10) = 1.0f;
    v8 = (v8 + 28);
    M(f32, v8, 0x4) = 0.05f;
    M(s32, v8, 0xc) = 0;
    M(s32, v8, 0x10) = 0;
    v8 = (v8 + 28);
    M(f32, v8, 0x4) = 0.05f;
    M(f32, v8, 0xc) = 1.0f;
    M(s32, v8, 0x10) = 0;
    M(s32, a1, 0x1128) = 0;
    M(s32, a1, 0x112c) = 0;
    M(Block12, a1, 0x1130) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 128);
    M(s32, a1, 0x113c) = 0;
    M(s32, a1, 0x1140) = 0;
    M(f32, a1, 0x1144) = ((v18 * 1.4142135f) * 1.4712644f);
    M(s32, a1, 0x1148) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
    M(s32, a1, 0x114c) = -54;
}
