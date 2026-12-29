#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod154MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20;
    f32 v24;
    f32 v28;
    s32 pad2C;
    s32 v30;
    s32 v34;
    s32 v38;
    s32 v3C;
    s32 pad40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    M(s32, v14, 0x10) = a1;
    v34 = (v14 + 148);
    v38 = (v14 + 248);
    while (((u32)v34 < v38)) {
        if (M(s32, v34, 0x8) == a1) {
            v3C = ((M(s32, v14, 0x1c)) + (M(s32, v34, 0xc)));
            v20 = ((M(f32, v14, 0x14) + (M(f32, v34, 0x10) * njSin(v3C))) - (njSin(M(s32, v14, 0x1c)) * 5e+02f));
            v24 = 1e+02f;
            v28 = ((M(f32, v14, 0x18) + (M(f32, v34, 0x10) * njCos(v3C))) - (njCos(M(s32, v14, 0x1c)) * 5e+02f));
            if (0.0f <= M(f32, v34, 0x10)) {
                v30 = ((u8 *)&v20);
            } else {
                v30 = 0;
            }
            if (M(s32, v34, 0x4) >= 0) {
                M(s32, v34, 0x4) = 0;
                SePlayHeld(*(s32 *)v34, v30);
            } else {
                M(s32, v34, 0x4) = SePlayHeld(*(s32 *)v34, v30);
            }
        }
        v34 = (v34 + 20);
    }
}
