#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod193UnitTick(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x11c);
    if (M(s32, v4, 0xab0) < 0) return;
    vC = 0;
    v8 = 0;
    while (v8 < 4) {
        if (0.0f < ((struct { u8 pad[0xab4]; struct { f32 a; u8 p[8]; } e[1]; } *)v4)->e[v8].a) {
            ((struct { u8 pad[0xab4]; struct { f32 a; u8 p[8]; } e[1]; } *)v4)->e[v8].a = (((struct { u8 pad[0xab4]; struct { f32 a; u8 p[8]; } e[1]; } *)v4)->e[v8].a - 0.05f);
            vC = (vC + 1);
        }
        v8 = (v8 + 1);
    }
    if (!(vC || (M(s32, a0, 0x48) == 165))) {
        M(s32, v4, 0xab0) = -1;
    }
}
