#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod107Spawn(s32);

void func_010730F8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 28);
    vC = 0;
    while (vC < 3) {
        if (*(f32 *)v8 <= 0.0f) goto L228;
        if (M(f32, v8, 0x4) < 1.0f) {
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 6.25f);
            if (M(s32, v8, 0x8) < 8) {
                *(f32 *)v8 = M(f32, v8, 0x4) = njSin(((M(s32, v8, 0x8)) * 0x800));
            } else {
                *(f32 *)v8 = M(f32, v8, 0x4) = 1.0f;
            }
        } else {
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.0078125f);
            *(f32 *)v8 = (*(f32 *)v8 - 0.020833334f);
        }
        if (!vC) {
            if (M(s32, v8, 0x8) < 8) {
                if (((M(s32, v8, 0x8)) & 1)) {
                    PtclBtlDustSpawn(2, (M(f32, v8, 0xc) + (njSin(((M(s32, a0, 0xa8)) - 0x800)) * (M(f32, v8, 0x18) + (M(f32, v8, 0x4) * 3e+02f)))), (M(f32, v8, 0x14) + (njCos(((M(s32, a0, 0xa8)) - 0x800)) * (M(f32, v8, 0x18) + (M(f32, v8, 0x4) * 3e+02f)))), 0);
                }
                if (((M(s32, v8, 0x8) == 3) || (M(s32, v8, 0x8) == 5))) {
                    FxMod107Spawn(a0);
                }
            } else if (!(!(M(s32, v8, 0x8) < 24) || (((M(s32, v8, 0x8)) & 7) != 1))) {
                PtclBtlDustSpawn(2, (M(f32, v8, 0xc) + (njSin(((M(s32, a0, 0xa8)) - 0x800)) * (M(f32, v8, 0x18) + (M(f32, v8, 0x4) * 3e+02f)))), (M(f32, v8, 0x14) + (njCos(((M(s32, a0, 0xa8)) - 0x800)) * (M(f32, v8, 0x18) + (M(f32, v8, 0x4) * 3e+02f)))), 0);
            }
        }
        M(s32, v8, 0x8)++;
        L228:;
        vC = (vC + 1);
        v8 = (v8 + 28);
    }
}
