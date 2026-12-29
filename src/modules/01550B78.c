#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01550B78(s32 a0) {
    s32 v4;
    s32 v8;
    v8 = (a0 + 4);
    v4 = 0;
    for (; v4 < 12; v4 = (v4 + 1), v8 = (v8 + 64)) {
        if (*(s32 *)v8 <= 0) continue;
        switch (*(s32 *)v8) {
        case 1:
            M(s32, v8, 0x4)--;
            if (M(s32, v8, 0x4) <= 0) {
                (*(s32 *)v8)++;
            }
            break;
        case 2:
        case 3:
            M(f32, v8, 0x28) = (M(f32, v8, 0x28) + 0.03125f);
            if (1.0f <= M(f32, v8, 0x28)) {
                M(f32, v8, 0x28) = 1.0f;
            }
            if (*(s32 *)v8 == 2) {
                if (0.5f <= M(f32, v8, 0x28)) {
                    (*(s32 *)v8)++;
                }
            } else {
                M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.015625f);
            }
            if (1.0f <= M(f32, v8, 0x8)) {
                M(f32, v8, 0x8) = 1.0f;
                (*(s32 *)v8)++;
            }
            M(f32, v8, 0x20) = (M(f32, UnitPartPosition(v4, 1), 0x4) - (((M(f32, v8, 0x14) * 2.0f) * (1.0f - M(f32, v8, 0x8))) * (1.0f - M(f32, v8, 0x8))));
            M(f32, v8, 0x30) = (((1.0f - M(f32, v8, 0x28)) * (1.0f - M(f32, v8, 0x28))) + 1.0f);
            M(f32, v8, 0x34) = M(f32, v8, 0x28);
            M(f32, v8, 0x38) = (2.0f - M(f32, v8, 0x28));
            M(f32, v8, 0x3c) = njSin(((s32)(M(f32, v8, 0x28) * 16384.0f)));
            break;
        case 4:
            break;
        case 5:
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) + 0.017857144f);
            if (2.0f <= M(f32, v8, 0xc)) {
                M(f32, v8, 0xc) = 2.0f;
                M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.0125f);
                if (M(f32, v8, 0x8) <= 0.0f) {
                    M(s32, v8, 0x8) = 0;
                    *(s32 *)v8 = 0;
                }
                M(f32, v8, 0x28) = M(f32, v8, 0x8);
                M(f32, v8, 0x34) = (M(f32, v8, 0x34) - 0.0125f);
                M(f32, v8, 0x38) = (M(f32, v8, 0x38) - 0.00625f);
                M(f32, v8, 0x3c) = (M(f32, v8, 0x3c) + 0.0125f);
            }
            break;
        }
        M(s32, v8, 0x18) = ((M(s32, v8, 0x18)) + 0x100);
        M(f32, v8, 0x2c) = (M(f32, v8, 0x2c) - 0.025f);
        if (M(f32, v8, 0x2c) < 0.0f) {
            M(f32, v8, 0x2c) = (M(f32, v8, 0x2c) + 1.0f);
        }
    }
}
