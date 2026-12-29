#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gItemsPtr[];
extern u8 gPartyMovesPtr[];
extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_014C0718(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    M(s32, a1, 0x30) = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    M(s32, a1, 0x34) = 0;
    M(s32, a1, 0x38) = 0;
    M(s32, a1, 0x3c) = 0;
    M(s32, a1, 0x40) = 0;
    M(f32, a1, 0x50) = 0.9f;
    M(s32, a1, 0x54) = 16;
    M(s32, a1, 0x44) = 0;
    M(s32, a1, 0x48) = 0;
    M(s32, a1, 0x4c) = -1;
    UtilFillWords((a1 + 88), 96, 0);
    vC = (a1 + 0x1d8);
    v8 = (a1 + 88);
    v14 = 1;
    v10 = *(s32 *)btlUnitsPtr;
    while (((u32)v8 < vC)) {
        M(s32, v8, 0x4) = 0;
        if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v14)) {
            M(s32, a1, 0x44)++;
            *(s32 *)v8 = v10;
            M(s32, v8, 0x8) = 0;
            M(s32, v8, 0xc) = M(s32, v8, 0x14) = ((s32)((((f32)(syRand())) / 32768.0f) * 255.0f));
            M(s32, v8, 0x10) = M(s32, v8, 0x18) = 0;
            M(s32, v8, 0x1c) = (((s32)((((f32)(syRand())) / 32768.0f) * 2e+01f)) + 60);
        }
        v8 = (v8 + 32);
        v14 = (v14 << 1);
        v10 = (v10 + 0x254);
    }
    v14 = (a1 + 0x1d8);
    UtilFillWords(v14, 0x1a4, 0);
    M(s32, a1, 0x48) = 1;
    v10 = 0;
    while (v10 < 4) {
        ((struct { u8 pad[4]; struct { f32 a; u8 p[24]; } e[1]; } *)v14)->e[v10].a = 0.3f;
        ((struct { u8 pad[12]; struct { f32 a; u8 p[24]; } e[1]; } *)v14)->e[v10].a = (v10 & 1 ? 0.0f : 1.0f);
        ((struct { u8 pad[16]; struct { f32 a; u8 p[24]; } e[1]; } *)v14)->e[v10].a = (v10 & 2 ? 0.0f : 1.0f);
        ((struct { u8 pad[20]; struct { s32 a; u8 p[24]; } e[1]; } *)v14)->e[v10].a = 0;
        ((struct { u8 pad[24]; struct { s32 a; u8 p[24]; } e[1]; } *)v14)->e[v10].a = 0;
        v10 = (v10 + 1);
    }
    M(s32, v14, 0x70) = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]);
    M(s32, v14, 0x74) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v14, 0x78) = 0;
    M(s32, v14, 0x80) = 0;
    M(s32, v14, 0x84) = 0;
    if (*(s32 *)(M(s32, a0, 0x18)) < 4) {
        if (M(s32, M(s32, a0, 0x18), 0x48) == 163) {
            M(f32, v14, 0x88) = ((f32)(M(s16, ((*(s32 *)(*(s32 *)gItemsPtr)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)gItemsPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x4)));
        } else {
            M(f32, v14, 0x88) = ((f32)(M(s16, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)gPartyMovesPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x1c)));
        }
    } else {
        vC = M(s32, M(s32, a0, 0x18), 0x120);
        M(f32, v14, 0x88) = ((f32)(((struct { u8 pad[0x100]; struct { s16 a; u8 p[58]; } e[1]; } *)vC)->e[M(s32, M(s32, a0, 0x18), 0x74)].a));
    }
    M(f32, v14, 0x88) = (M(f32, v14, 0x88) * 1.3333334f);
}
