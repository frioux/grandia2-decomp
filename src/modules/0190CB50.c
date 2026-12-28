#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_0190CB50(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (s32)((u8 *)&((struct { u8 pad[76]; struct { u8 b[52]; } e[1]; } *)v4)->e[M(s32, v4, 0x10)]);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[*(s32 *)(M(s32, a0, 0x11c))]);
    if (M(s32, v4, 0x10) >= 24) return;
    M(s32, v8, 0xc) = 1;
    if (*(s32 *)vC == 5) {
        M(s32, v8, 0x1c) = ((s32)(((f32)(M(s32, a0, 0xa8))) + ((((f32)(M(s32, v4, 0x10))) - 12.0f) * 682.6667f)));
    } else {
        M(s32, v8, 0x1c) = ((s32)(((f32)(M(s32, a0, 0xa8))) - ((((f32)(M(s32, v4, 0x10))) - 12.0f) * 682.6667f)));
    }
    M(f32, v8, 0x10) = (njSin(M(s32, v8, 0x1c)) * 4e+01f);
    M(f32, v8, 0x18) = (njCos(M(s32, v8, 0x1c)) * 4e+01f);
    M(f32, v8, 0x14) = -1.0f;
    *(f32 *)v8 = (M(f32, a0, 0x80) + (njSin(M(s32, a0, 0xa8)) * 2.5e+02f));
    M(f32, v8, 0x8) = (M(f32, a0, 0x88) + (njCos(M(s32, a0, 0xa8)) * 2.5e+02f));
    M(f32, v8, 0x4) = 1.2e+02f;
    *(f32 *)v8 = (*(f32 *)v8 + (M(f32, v8, 0x10) * 3.0f));
    M(f32, v8, 0x4) = (M(f32, v8, 0x4) + (M(f32, v8, 0x14) * 3.0f));
    M(f32, v8, 0x8) = (M(f32, v8, 0x8) + (M(f32, v8, 0x18) * 3.0f));
    M(s32, v4, 0x10)++;
}
