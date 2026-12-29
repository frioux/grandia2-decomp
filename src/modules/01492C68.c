#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod149Spawn3(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    v8 = (a0 + 0x291c);
    vC = 0;
    while (vC < 192) {
        if (*(s32 *)v8 < 0) {
            break;
        }
        vC = (vC + 1);
        v8 = (v8 + 28);
    }
    if (vC >= 192) {
    } else {
        M(f32, v8, 0x18) = (((f32)(syRand())) / 32768.0f);
        M(f32, v8, 0x10) = ((((((f32)(syRand())) / 32768.0f) - 0.5f) * (1.0f - M(f32, v8, 0x18))) * 3e+01f);
        M(f32, v8, 0x14) = ((((((f32)(syRand())) / 32768.0f) - 0.5f) * (1.0f - M(f32, v8, 0x18))) * 3e+01f);
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) * 4e+02f);
        M(f32, v8, 0x4) = (*(f32 *)a1 + (M(f32, v8, 0x10) * 8.0f));
        M(f32, v8, 0x8) = 75.0f;
        M(f32, v8, 0xc) = (M(f32, a1, 0x8) + (M(f32, v8, 0x14) * 8.0f));
        *(s32 *)v8 = 0;
    }
}
