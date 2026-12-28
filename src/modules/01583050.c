#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01583050(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    s32 pad40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    s32 pad50;
    s32 pad54;
    s32 pad58;
    s32 pad5C;
    s32 pad60;
    s32 pad64;
    s32 pad68;
    s32 pad6C;
    s32 v70;
    s32 v74;
    f32 v78;
    v10 = a1;
    v14 = (a1 + (a2 * 20));
    while (((u32)v10 < v14)) {
        *(s32 *)v10 = ((-((s32)(((f32)((M(s32, a0, 0x9c)) - (M(s32, a0, 0x98)))) * (((f32)(syRand())) / 32768.0f)))) - (M(s32, a0, 0x98)));
        M(s32, v10, 0x4) = ((s32)((((f32)(syRand())) / 32768.0f) * 65535.0f));
        v70 = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        v74 = ((s32)((((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.25f) * 16384.0f));
        v78 = (M(f32, a0, 0x7c) * (((f32)(syRand())) / 32768.0f));
        M(f32, v10, 0x8) = (((njCos(v74) * njCos(v70)) * v78) + *(f32 *)a3);
        M(f32, v10, 0xc) = (njSin(v74) * v78);
        M(f32, v10, 0x10) = (((njCos(v74) * njSin(v70)) * v78) + M(f32, a3, 0x8));
        v10 = (v10 + 20);
    }
}
