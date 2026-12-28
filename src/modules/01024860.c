#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_01024860(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = ((M(s32, a0, 0x118)) + 152);
    v8 = 0;
    for (; v8 < 64; v8 = (v8 + 1), v4 = (v4 + 36)) {
        if (M(f32, v4, 0x4) <= 0.0f) continue;
        M(f32, v4, 0xc) = (M(f32, v4, 0xc) + (njSin(M(s32, v4, 0x18)) * M(f32, v4, 0x1c)));
        M(f32, v4, 0x14) = (M(f32, v4, 0x14) + (njCos(M(s32, v4, 0x18)) * M(f32, v4, 0x1c)));
        M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) * 0.97f);
        switch (((*(s32 *)v4) & 255)) {
        case 0:
            M(f32, v4, 0x10) = (((M(f32, v4, 0x10) - 5e+01f) * 0.9f) + 5e+01f);
            if (M(f32, v4, 0x10) <= 56.0f) {
                (*(s32 *)v4)++;
            }
            break;
        case 1:
            M(f32, v4, 0x10) = (((M(f32, v4, 0x10) - 5e+01f) * 1.1f) + 5e+01f);
            if (!(!(1e+02f < M(f32, v4, 0x10)) || ((*(s32 *)v4) & 0x100))) {
                M(f32, v4, 0x8) = (M(f32, v4, 0x8) + 0.03f);
                M(f32, v4, 0x4) = (M(f32, v4, 0x4) - 0.041666668f);
            }
        }
        if (!((*(s32 *)v4) & 0x100)) {
            vC = 1;
            v10 = ((*(s32 *)btlUnitsPtr) + 0x199c);
            vC = 0x800;
            while (vC > 0) {
                if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & vC)) {
                    if ((njDistanceP2P((v4 + 12), UnitPartPosition(*(s32 *)v10, 1)) < (M(f32, v10, 0x70) + 1e+01f))) {
                        UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 2);
                        *(s32 *)v4 = ((*(s32 *)v4) | 0x100);
                        M(f32, v4, 0x8) = (M(f32, v4, 0x8) + 0.5f);
                        M(f32, v4, 0x4) = (M(f32, v4, 0x4) * 0.7f);
                    }
                }
                vC = (vC >> 1);
                v10 = (v10 - 0x254);
            }
        } else {
            if (((*(s32 *)v4) & 0x200)) {
                M(f32, v4, 0x8) = (M(f32, v4, 0x8) + 0.04f);
                M(f32, v4, 0x4) = (M(f32, v4, 0x4) - 0.021875f);
            } else {
                M(f32, v4, 0x8) = (M(f32, v4, 0x8) + 0.08f);
                M(f32, v4, 0x4) = (M(f32, v4, 0x4) - 0.03125f);
            }
            if (M(f32, v4, 0x4) <= 0.5f) {
                M(s32, v4, 0x20) = 1;
            } else if (M(f32, v4, 0x4) <= 0.2f) {
                M(s32, v4, 0x20) = 2;
            }
        }
        if (M(f32, v4, 0x8) < 1.0f) {
            M(f32, v4, 0x8) = (M(f32, v4, 0x8) + 0.03f);
            if (1.0f < M(f32, v4, 0x8)) {
                M(f32, v4, 0x8) = 1.0f;
            }
        }
    }
}
