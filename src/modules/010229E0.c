#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_010229E0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 144);
    v8 = 0;
    while (v8 < 9) {
        *(f32 *)v4 = (((((f32)(syRand())) / 32768.0f) * 0.2f) + 0.8f);
        M(f32, v4, 0x4) = (((((f32)(syRand())) / 32768.0f) * 3e+01f) + 2e+01f);
        M(s32, v4, 0x8) = ((s32)(((f32)(v8 * 0x1c71)) + ((((f32)(syRand())) / 32768.0f) * 3.64e+03f)));
        M(s32, v4, 0xc) = ((s32)(((((f32)(syRand())) / 32768.0f) + 0.05f) * 4096.0f));
        v8 = (v8 + 1);
        v4 = (v4 + 16);
    }
}
