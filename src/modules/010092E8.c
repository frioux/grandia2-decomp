#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_010092E8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 204);
    vC = ((*(s32 *)btlUnitsPtr) + ((M(s32, a0, 0x58)) * 0x254));
    M(s32, v4, 0x5c) = 1;
    M(s32, v4, 0x60) = 4;
    M(s32, v4, 0x64) = 0;
    v10 = 0;
    while (v10 < 8) {
        *(f32 *)v8 = 1.0f;
        M(s32, v8, 0x10) = M(s32, a0, 0xa8);
        M(f32, v8, 0x4) = M(f32, a0, 0x80);
        M(f32, v8, 0xc) = M(f32, a0, 0x88);
        M(s32, v8, 0x8) = 0;
        v10 = (v10 + 1);
        v8 = (v8 + 20);
    }
}
