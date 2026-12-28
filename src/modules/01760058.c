#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 gItemsPtr[];
extern u8 gPartyMovesPtr[];
extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern u8 D_01761F60[];
extern s32 func_01760670(s32, s32, s32, s32);

void func_01760058(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    func_0010C048(a1, 0x112, 0);
    M(f32, a1, 0x17c) = M(f32, a1, 0x180) = 1.0f;
    M(s32, a1, 0x188) = (a1 + 0x168);
    M(s32, a1, 0x18c) = (a1 + 0x190);
    v10 = 0;
    v14 = (a1 + 0x190);
    while (v10 < 30) {
        *(s16 *)v14 = M(s16, v14, 0x2) = 0x258;
        M(s16, v14, 0x4) = M(s16, v14, 0x6) = ((*(s16 *)v14) >> 1);
        M(s16, v14, 0x8) = M(s16, v14, 0xa) = 0;
        M(s16, v14, 0xc) = M(s16, v14, 0xe) = 255;
        M(s16, v14, 0x10) = v10;
        M(s16, v14, 0x12) = 0;
        v14 = (v14 + 20);
        v10 = (v10 + 1);
    }
    M(s32, a1, 0x3e8) = 0;
    M(s32, a1, 0x3ec) = 0;
    M(s32, a1, 0x3f0) = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    M(s32, a1, 0x444) = 0;
    M(s32, a1, 0x424) = 0;
    v8 = *(s32 *)btlUnitsPtr;
    vC = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    while (vC) {
        if (vC & 1) {
            ((struct { u8 pad[0x3f4]; struct { s32 a; } e[1]; } *)a1)->e[M(s32, a1, 0x424)].a = v8;
            M(s32, a1, 0x424)++;
        }
        vC = ((u32)vC >> 1);
        v8 = (v8 + 0x254);
    }
    if (*(s32 *)(M(s32, a0, 0x18)) < 4) {
        if (M(s32, M(s32, a0, 0x18), 0x48) == 163) {
            M(s32, a1, 0x428) = M(s8, ((*(s32 *)(*(s32 *)gItemsPtr)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)gItemsPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x1);
            M(f32, a1, 0x438) = ((f32)(M(s16, ((*(s32 *)(*(s32 *)gItemsPtr)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)gItemsPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x4)));
        } else {
            M(s32, a1, 0x428) = M(s8, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)gPartyMovesPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x17);
            M(f32, a1, 0x438) = ((f32)(M(s16, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)gPartyMovesPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x1c)));
        }
    } else {
        v18 = M(s32, M(s32, a0, 0x18), 0x120);
        M(s32, a1, 0x428) = M(s8, (({ register s32 b = v18; b; }) + ({ (M(s32, M(s32, a0, 0x18), 0x74)) * 60; })), 0xfa);
        M(f32, a1, 0x438) = ((f32)(((struct { u8 pad[0x100]; struct { s16 a; u8 p[58]; } e[1]; } *)v18)->e[M(s32, M(s32, a0, 0x18), 0x74)].a));
    }
    M(s32, a1, 0x428) = *(s32 *)((u8 *)&((struct { u8 b[4]; } *)D_01761F60)[M(s32, a1, 0x428)]);
    switch (M(s32, a1, 0x428)) {
    case 0:
        M(Block12, a1, 0x42c) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 128);
        M(s32, a1, 0x438) = 0;
        break;
    case 1:
        M(Block12, a1, 0x42c) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 128);
        break;
    case 2:
        *(s32 *)(a1 + 0x42c) = 0;
        M(s32, (a1 + 0x42c), 0x4) = 0;
        M(s32, (a1 + 0x42c), 0x8) = 0;
        M(f32, a1, 0x438) = 9e+02f;
        break;
    }
    if (!(M(s32, a1, 0x428))) {
        M(s32, a1, 0x43c) = 1;
    } else {
        M(s32, a1, 0x43c) = ((s32)((((M(f32, a1, 0x438) * 3.141592f) * M(f32, a1, 0x438)) * (((((f32)syRand()) / 32768.0f) * 0.5f) + 1.0f)) / 1e+05f));
    }
    M(s32, a1, 0x440) = func_0010F410(((M(s32, a1, 0x43c)) * 116));
    func_01760670(a0, a1, M(s32, a1, 0x440), M(s32, a1, 0x43c));
}
