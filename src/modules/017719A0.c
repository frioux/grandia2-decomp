#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];

void func_017719A0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    f32 v20;
    f32 v24;
    f32 v28;
    s32 pad2C;
    f32 v30;
    f32 v34;
    f32 v38;
    s32 pad3C;
    f32 v40;
    v4 = M(s32, a0, 0x14);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v18 = (v4 + 0x170);
    v8 = M(s32, v4, 0x440);
    vC = (s32)((u8 *)&((struct { u8 b[116]; } *)(M(s32, v4, 0x440)))[M(s32, v4, 0x43c)]);
    while (((u32)v8 < vC)) {
        if (*(s32 *)v8 == 1) {
            v10 = (v8 + 20);
            v14 = (v8 + 116);
            while (((u32)v10 < v14)) {
                if (*(s32 *)v10 == 1) {
                    v40 = (((f32)(M(s32, v10, 0x4))) / 6e+01f);
                    v20 = (M(f32, v8, 0x8) + (njCos(M(s32, v10, 0x8)) * M(f32, v10, 0x10)));
                    v24 = (M(f32, v8, 0xc) + M(f32, v10, 0x18));
                    v28 = (M(f32, v8, 0x10) + (njSin(M(s32, v10, 0x8)) * M(f32, v10, 0x10)));
                    v30 = (v20 - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
                    v34 = (v24 - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
                    v38 = (v28 - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
                    njUnitVector(((u8 *)&v30));
                    *(f32 *)v18 = (M(f32, v8, 0x8) - ((v30 * 6e+02f) * 0.25f));
                    M(f32, v18, 0x4) = (M(f32, v8, 0xc) - ((v34 * 6e+02f) * 0.25f));
                    M(f32, v18, 0x8) = (M(f32, v8, 0x10) - ((v38 * 6e+02f) * 0.25f));
                    M(s32, v18, 0x14) = M(s32, v10, 0xc);
                    njDrawSprite3D(v18, ((M(s32, v10, 0x4)) >> 1), 49);
                }
                v10 = (v10 + 32);
            }
        }
        v8 = (v8 + 116);
    }
}
