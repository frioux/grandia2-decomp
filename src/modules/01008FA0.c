#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01008FA0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 108);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    M(f32, v4, 0x58) = 1.0f;
    v10 = 0;
    while (v10 < 4) {
        *(f32 *)v8 = 1.0f;
        M(s32, v8, 0x14) = ((M(s32, a0, 0xa8)) + ((v10 * 0x4000) & 0xffff));
        M(f32, v8, 0x8) = (M(f32, vC, 0x80) + (njSin(((M(s32, v8, 0x14)) + 0x8000)) * 3e+02f));
        M(f32, v8, 0x10) = (M(f32, vC, 0x88) + (njCos(((M(s32, v8, 0x14)) + 0x8000)) * 3e+02f));
        M(s32, v8, 0xc) = 0;
        M(f32, v8, 0x4) = floorf(((((f32)((u32)(M(s32, M(s32, v4, 0x68), 0x4)))) - 2.0f) * (((f32)(syRand())) / 32768.0f)));
        v10 = (v10 + 1);
        v8 = (v8 + 24);
    }
}
