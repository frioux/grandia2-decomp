#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 gItemsPtr[];
extern u8 gPartyMovesPtr[];
extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern u8 D_01702430[];
extern u8 D_01702470[];

void func_01700058(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    f32 v18;
    func_0010C048(a1, 0x3cdf, 0);
    if (*(s32 *)(M(s32, a0, 0x18)) < 4) {
        if (M(s32, M(s32, a0, 0x18), 0x48) == 163) {
            v8 = M(s8, ((*(s32 *)(*(s32 *)gItemsPtr)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)gItemsPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x1);
        } else {
            v8 = M(s8, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)gPartyMovesPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x17);
        }
    } else {
        vC = M(s32, M(s32, a0, 0x18), 0x120);
        v8 = M(s8, (({ register s32 b = vC; b; }) + ({ (M(s32, M(s32, a0, 0x18), 0x74)) * 60; })), 0xfa);
    }
    M(s32, a1, 0x164) = *(s32 *)((u8 *)&((struct { u8 b[4]; } *)D_01702430)[v8]);
    M(s32, a1, 0x168) = *(s32 *)((u8 *)&((struct { u8 b[4]; } *)D_01702470)[v8]);
    M(f32, a1, 0x74) = M(f32, a1, 0x78) = 1.0f;
    M(s32, a1, 0x80) = (a1 + 96);
    M(s32, a1, 0x84) = (a1 + 136);
    v8 = 0;
    vC = (a1 + 136);
    while (v8 < 8) {
        *(s16 *)vC = M(s16, vC, 0x2) = 24;
        M(s16, vC, 0x4) = M(s16, vC, 0x6) = ((*(s16 *)vC) >> 1);
        M(s16, vC, 0x8) = M(s16, vC, 0xa) = 0;
        M(s16, vC, 0xc) = M(s16, vC, 0xe) = 255;
        M(s16, vC, 0x10) = v8;
        M(s16, vC, 0x12) = 0;
        vC = (vC + 20);
        v8 = (v8 + 1);
    }
    M(s32, a1, 0x128) = 0;
    M(s32, a1, 0x12c) = 0;
    M(s32, a1, 0x160) = 0;
    vC = *(s32 *)btlUnitsPtr;
    v10 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    while (v10) {
        if (v10 & 1) {
            ((struct { u8 pad[0x130]; struct { s32 a; } e[1]; } *)a1)->e[M(s32, a1, 0x160)].a = vC;
            M(s32, a1, 0x160)++;
        }
        v10 = ((u32)v10 >> 1);
        vC = (vC + 0x254);
    }
    v8 = 0;
    v10 = (a1 + 0x16c);
    while (v8 < M(s32, a1, 0x160)) {
        *(s32 *)v10 = *(s32 *)(((struct { u8 pad[0x130]; struct { s32 a; } e[1]; } *)a1)->e[v8].a);
        M(s32, v10, 0x4) = 1;
        M(s32, v10, 0x8) = ((s32)(((f32)((M(s32, a1, 0x160)) * 15)) * (((f32)syRand()) / 32768.0f)));
        M(s32, v10, 0xc) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
        M(Block12, v10, 16) = M(Block12, ((struct { u8 pad[0x130]; struct { s32 a; } e[1]; } *)a1)->e[v8].a, 128);
        v18 = func_00118688(*(s32 *)v10);
        M(f32, v10, 0x14) = (v18 + 5e+01f);
        M(f32, v10, 0x1c) = ((M(f32, ((struct { u8 pad[0x130]; struct { s32 a; } e[1]; } *)a1)->e[v8].a, 0x70) + (v18 - func_00118738(*(s32 *)v10))) * 0.5f);
        M(f32, v10, 0x20) = 1.0f;
        M(s32, v10, 0x24) = -1;
        M(s32, v10, 0x28) = -1;
        v14 = (v10 + 0x142c);
        vC = (v10 + 44);
        while ((u32)vC < v14) {
            M(s32, vC, 0x4) = 0;
            vC = (vC + 40);
        }
        v8 = (v8 + 1);
        v10 = (v10 + 0x142c);
    }
    if (M(s32, a1, 0x160) == 1) {
        M(s32, a1, 0x174) = 0;
    }
}
