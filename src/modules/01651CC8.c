#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01652210(s32);

void func_01651CC8(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    s32 pad10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x40];
    s32 v60;
    f32 v64;
    s32 v68;
    s32 pad6C;
    s32 v70;
    v14 = (a0 + 48);
    func_01652210(a0);
    M(s32, a0, 0xd4) = ((M(s32, v14, 0x30)) / (M(s32, v14, 0x34)));
    M(s32, a0, 0xd8) = ((M(s32, v14, 0x38)) / (M(s32, v14, 0x3c)));
    M(s32, a0, 0xdc) = ((s32)((M(f32, v14, 0x40) / ((f32)(M(s32, v14, 0x44)))) * 256.0f));
    M(s32, a0, 0xe0) = ((s32)((M(f32, v14, 0x48) / ((f32)(M(s32, v14, 0x4c)))) * 256.0f));
    M(s32, a0, 0xe4) = ((s32)((M(f32, v14, 0x50) / ((f32)(M(s32, v14, 0x54)))) * 256.0f));
    M(s32, a0, 0xe8) = ((s32)((M(f32, v14, 0x58) / ((f32)(M(s32, v14, 0x5c)))) * 256.0f));
    M(s32, a0, 0xec) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, a0, 0xf0) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    v60 = 0;
    v64 = 1.0f;
    v68 = 0;
    njUnitMatrix(((u8 *)v20));
    v70 = ((M(s32, v14, 0x78)) / (M(s32, v14, 0x7c)));
    v4 = 0;
    while (v4 < 2) {
        njRotateXYZ(((u8 *)v20), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)));
        njCalcVector(((u8 *)v20), ((u8 *)&v60), (s32)((u8 *)&((struct { u8 pad[244]; struct { u8 b[12]; } e[1]; } *)a0)->e[v4]));
        njUnitMatrix((s32)((u8 *)&((struct { u8 pad[0x10c]; struct { u8 b[64]; } e[1]; } *)a0)->e[v4]));
        njRotateXYZ((s32)((u8 *)&((struct { u8 pad[0x10c]; struct { u8 b[64]; } e[1]; } *)a0)->e[v4]), (((((f32)(syRand())) / 32768.0f) < 0.5f) ? v70 : (-v70)), (((((f32)(syRand())) / 32768.0f) < 0.5f) ? v70 : (-v70)), (((((f32)(syRand())) / 32768.0f) < 0.5f) ? v70 : (-v70)));
        v4 = (v4 + 1);
    }
    M(s32, a0, 0x18c) = ((M(s32, v14, 0x24)) + 10);
}
