#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01A023D0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 100);
    vC = 0;
    while (vC < 16) {
        if (*(s32 *)v8 <= 0) break;
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.125f);
        if (1.0f < M(f32, v8, 0x4)) {
            M(f32, v8, 0x4) = 1.0f;
        }
        M(f32, v8, 0x10) = (1.0f - njSin(((s32)((((f32)(M(s32, v8, 0x8))) / ((f32)(*(s32 *)v8))) * 16384.0f))));
        M(f32, v8, 0x10) = ((M(f32, v8, 0x10) * M(f32, v8, 0x10)) * M(f32, v8, 0x10));
        M(f32, v8, 0x14) = (1.0f - njCos(((s32)((((f32)(M(s32, v8, 0x8))) / ((f32)(*(s32 *)v8))) * 16384.0f))));
        M(f32, v8, 0x14) = (1.0f - (M(f32, v8, 0x14) * M(f32, v8, 0x14)));
        M(s32, v8, 0x8)++;
        if (M(s32, v8, 0x8) >= *(s32 *)v8) {
            *(s32 *)v8 = 0;
        }
        vC = (vC + 1);
        v8 = (v8 + 32);
    }
}
