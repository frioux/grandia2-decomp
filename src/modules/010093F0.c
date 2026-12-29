#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01008FA0(s32);

void func_010093F0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    vC = (v4 + 204);
    if (M(s32, v4, 0x5c) <= 0) return;
    switch (M(s32, v4, 0x5c)) {
    case 1:
        M(f32, vC, 0x4) = (M(f32, a0, 0x80) + ((njSin(((M(s32, a0, 0xa8)) + 0x4000)) * 5.0f) * ((f32)(M(s32, v4, 0x64)))));
        M(f32, vC, 0xc) = (M(f32, a0, 0x88) + ((njCos(((M(s32, a0, 0xa8)) + 0x4000)) * 5.0f) * ((f32)(M(s32, v4, 0x64)))));
        vC = (vC + 20);
        M(f32, vC, 0x4) = (M(f32, a0, 0x80) - ((njSin(((M(s32, a0, 0xa8)) + 0x4000)) * 5.0f) * ((f32)(M(s32, v4, 0x64)))));
        M(f32, vC, 0xc) = (M(f32, a0, 0x88) - ((njCos(((M(s32, a0, 0xa8)) + 0x4000)) * 5.0f) * ((f32)(M(s32, v4, 0x64)))));
        vC = (vC + 20);
        M(f32, vC, 0x4) = (M(f32, a0, 0x80) + ((njSin(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+01f) * ((f32)(M(s32, v4, 0x64)))));
        M(f32, vC, 0xc) = (M(f32, a0, 0x88) + ((njCos(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+01f) * ((f32)(M(s32, v4, 0x64)))));
        vC = (vC + 20);
        M(f32, vC, 0x4) = (M(f32, a0, 0x80) - ((njSin(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+01f) * ((f32)(M(s32, v4, 0x64)))));
        M(f32, vC, 0xc) = (M(f32, a0, 0x88) - ((njCos(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+01f) * ((f32)(M(s32, v4, 0x64)))));
        break;
    case 2:
        M(s32, v4, 0x60) = 8;
        M(s32, v4, 0x64) = 0;
        M(s32, v4, 0x5c)++;
    case 3:
        v10 = v14 = ((s32)(((f32)(M(s32, v4, 0x64))) * 256.0f));
        v10 = ((s32)(((f32)v10) + (((f32)(0x4000 - v10)) * (((f32)((M(s32, v4, 0x64)) & 15)) * 0.0625f))));
        v14 = ((s32)(((f32)v14) + (((f32)(0x4000 - v14)) * (((f32)(((M(s32, v4, 0x64)) + 6) & 15)) * 0.0625f))));
        M(s32, vC, 0x10) = ((M(s32, a0, 0xa8)) + v10);
        vC = (vC + 20);
        M(s32, vC, 0x10) = ((M(s32, a0, 0xa8)) + v14);
        vC = (vC + 20);
        M(s32, vC, 0x10) = ((M(s32, a0, 0xa8)) - v10);
        vC = (vC + 20);
        M(s32, vC, 0x10) = ((M(s32, a0, 0xa8)) - v14);
        vC = (vC + 20);
        M(s32, vC, 0x10) = (((M(s32, a0, 0xa8)) + v10) + 0x4000);
        vC = (vC + 20);
        M(s32, vC, 0x10) = (((M(s32, a0, 0xa8)) + v14) + 0x4000);
        vC = (vC + 20);
        M(s32, vC, 0x10) = (((M(s32, a0, 0xa8)) - v10) - 0x4000);
        vC = (vC + 20);
        M(s32, vC, 0x10) = (((M(s32, a0, 0xa8)) - v14) - 0x4000);
        vC = (v4 + 204);
        v14 = 0;
        while (v14 < 8) {
            M(f32, vC, 0x4) = (M(f32, v8, 0x80) - (njSin(M(s32, vC, 0x10)) * 3e+02f));
            M(f32, vC, 0xc) = (M(f32, v8, 0x88) - (njCos(M(s32, vC, 0x10)) * 3e+02f));
            v14 = (v14 + 1);
            vC = (vC + 20);
        }
        if (M(s32, v4, 0x64) >= 64) {
            func_00117848(1, 0xc0ffffff, 0xc000f0, 16);
            func_01008FA0(a0);
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x5c) = 0;
        }
        break;
    case 4:
        M(f32, vC, 0x4) = (M(f32, a0, 0x80) + ((njSin(((M(s32, a0, 0xa8)) + 0x4000)) * 5.0f) * ((f32)(24 - (M(s32, v4, 0x64))))));
        M(f32, vC, 0xc) = (M(f32, a0, 0x88) + ((njCos(((M(s32, a0, 0xa8)) + 0x4000)) * 5.0f) * ((f32)(24 - (M(s32, v4, 0x64))))));
        vC = (vC + 20);
        M(f32, vC, 0x4) = (M(f32, a0, 0x80) - ((njSin(((M(s32, a0, 0xa8)) + 0x4000)) * 5.0f) * ((f32)(24 - (M(s32, v4, 0x64))))));
        M(f32, vC, 0xc) = (M(f32, a0, 0x88) - ((njCos(((M(s32, a0, 0xa8)) + 0x4000)) * 5.0f) * ((f32)(24 - (M(s32, v4, 0x64))))));
        vC = (vC + 20);
        M(f32, vC, 0x4) = (M(f32, a0, 0x80) + ((njSin(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+01f) * ((f32)(24 - (M(s32, v4, 0x64))))));
        M(f32, vC, 0xc) = (M(f32, a0, 0x88) + ((njCos(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+01f) * ((f32)(24 - (M(s32, v4, 0x64))))));
        vC = (vC + 20);
        M(f32, vC, 0x4) = (M(f32, a0, 0x80) - ((njSin(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+01f) * ((f32)(24 - (M(s32, v4, 0x64))))));
        M(f32, vC, 0xc) = (M(f32, a0, 0x88) - ((njCos(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+01f) * ((f32)(24 - (M(s32, v4, 0x64))))));
        if (M(s32, v4, 0x64) >= 24) {
            M(s32, v4, 0x5c) = 0;
        }
        break;
    }
    M(s32, v4, 0x64)++;
}
