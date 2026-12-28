#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gItemsPtr[];
extern u8 gPartyMovesPtr[];
extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_01530698(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    M(s32, a1, 0x38) = 0;
    M(s32, a1, 0x3c) = 0;
    M(s32, a1, 0x40) = 0;
    M(s32, a1, 0x44) = 0;
    M(s32, a1, 0x48) = 0;
    v8 = 0;
    while (v8 < 12) {
        ((struct { u8 pad[76]; struct { s32 a; } e[1]; } *)a1)->e[v8].a = -1;
        v8 = (v8 + 1);
    }
    M(s32, a1, 0x7c) = 0;
    M(s32, a1, 0x80) = 0;
    M(s32, a1, 0x84) = 0;
    M(s32, a1, 0x88) = 0;
    M(s32, a1, 0x8c) = 0;
    M(s32, a1, 0x90) = 0;
    M(f32, a1, 0x94) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x80);
    M(f32, a1, 0x98) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x88);
    if (*(s32 *)(M(s32, a0, 0x18)) < 4) {
        if (M(s32, M(s32, a0, 0x18), 0x48) == 163) {
            M(f32, a1, 0x9c) = ((f32)(M(s16, ((*(s32 *)(*(s32 *)gItemsPtr)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)gItemsPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x4)));
        } else {
            M(f32, a1, 0x9c) = ((f32)(M(s16, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)gPartyMovesPtr)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x1c)));
        }
    } else {
        vC = M(s32, M(s32, a0, 0x18), 0x120);
        M(f32, a1, 0x9c) = ((f32)(((struct { u8 pad[0x100]; struct { s16 a; u8 p[58]; } e[1]; } *)vC)->e[M(s32, M(s32, a0, 0x18), 0x74)].a));
    }
    M(s32, a1, 0xa0) = ((((s32)(M(f32, a1, 0x9c) / 1.2e+02f)) * 17) + 60);
    M(s32, a1, 0xa4) = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    M(s32, a1, 0xa8) = -1;
}
