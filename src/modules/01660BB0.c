#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01660500(s32, s32, s32, s32);
extern s32 func_016607F0(s32, s32);

void func_01660BB0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    u8 v10[0x40];
    s32 v50;
    vC = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254));
    M(s32, a1, 0x38) = 0;
    M(s32, a1, 0x3c) = 0;
    M(f32, a1, 0x40) = 1.0f;
    M(f32, M(s32, a1, 0x8), 0x8) = M(f32, vC, 0x80);
    M(f32, M(s32, a1, 0x8), 0xc) = 0.25f;
    M(f32, M(s32, a1, 0x8), 0x10) = M(f32, vC, 0x88);
    M(s32, a1, 0x44) = 0;
    M(s32, a1, 0x4c) = 0;
    M(f32, M(s32, a1, 0x4), 0x8) = M(f32, vC, 0x80);
    M(f32, M(s32, a1, 0x4), 0xc) = 0.2f;
    M(f32, M(s32, a1, 0x4), 0x10) = M(f32, vC, 0x88);
    M(s32, a1, 0x54) = 0;
    M(s32, a1, 0x6c) = 0;
    M(s32, a1, 0x5c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, a1, 0x70) = 0x8000;
    M(s32, a1, 0x74) = 10;
    M(s32, a1, 0x78) = 60;
    M(f32, a1, 0x7c) = 0.1f;
    M(s32, a1, 0x80) = 60;
    M(s32, a1, 0x84) = 0;
    M(s32, a1, 0x9c) = 0;
    M(s32, a1, 0x8c) = M(s32, a1, 0x5c);
    M(s32, a1, 0xa0) = -0x471c;
    M(s32, a1, 0xa4) = 20;
    M(s32, a1, 0xa8) = 80;
    M(s32, a1, 0xac) = 0;
    M(s32, a1, 0xb0) = 80;
    M(s32, a1, 0xb4) = 0;
    M(s32, a1, 0xbc) = 0;
    v8 = (a1 + 192);
    *(f32 *)v8 = (M(f32, vC, 0x80) + ((njCos(0x4000) * 1.5e+02f) * 1.4142135f));
    M(f32, v8, 0x4) = 0.3f;
    M(f32, v8, 0x8) = (M(f32, vC, 0x88) + ((njSin(0x4000) * 1.5e+02f) * 1.4142135f));
    M(s32, v8, 0xc) = 0;
    M(s32, v8, 0x10) = 0;
    M(s32, v8, 0x14) = 0;
    v8 = (v8 + 24);
    *(f32 *)v8 = (M(f32, vC, 0x80) + ((njCos(0) * 1.5e+02f) * 1.4142135f));
    M(f32, v8, 0x4) = 0.3f;
    M(f32, v8, 0x8) = (M(f32, vC, 0x88) + ((njSin(0) * 1.5e+02f) * 1.4142135f));
    M(f32, v8, 0xc) = 1.0f;
    M(s32, v8, 0x10) = 0;
    M(s32, v8, 0x14) = 0;
    v8 = (v8 + 24);
    *(f32 *)v8 = (M(f32, vC, 0x80) + ((njCos(0x8000) * 1.5e+02f) * 1.4142135f));
    M(f32, v8, 0x4) = 0.3f;
    M(f32, v8, 0x8) = (M(f32, vC, 0x88) + ((njSin(0x8000) * 1.5e+02f) * 1.4142135f));
    M(s32, v8, 0xc) = 0;
    M(f32, v8, 0x10) = 1.0f;
    M(s32, v8, 0x14) = 0;
    v8 = (v8 + 24);
    *(f32 *)v8 = (M(f32, vC, 0x80) + ((njCos(0xc000) * 1.5e+02f) * 1.4142135f));
    M(f32, v8, 0x4) = 0.3f;
    M(f32, v8, 0x8) = (M(f32, vC, 0x88) + ((njSin(0xc000) * 1.5e+02f) * 1.4142135f));
    M(f32, v8, 0xc) = 1.0f;
    M(f32, v8, 0x10) = 1.0f;
    M(s32, v8, 0x14) = 0;
    M(s32, a1, 0x120) = 0;
    M(s32, a1, 0x128) = 0;
    v50 = 0;
    M(f32, M(s32, a1, 0xc), 0x8) = M(f32, vC, 0x80);
    M(f32, M(s32, a1, 0xc), 0x10) = M(f32, vC, 0x88);
    M(s32, M(s32, a1, 0xc), 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    njUnitMatrix(((u8 *)v10));
    func_01660500(a0, ((u8 *)&v50), M(s32, a1, 0xc), ((u8 *)v10));
    M(s32, a1, 0x9c4) = 0;
    M(s32, a1, 0x9cc) = 0;
    func_016607F0(a0, a1);
}
