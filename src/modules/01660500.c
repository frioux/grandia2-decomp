#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100920[];
extern u8 D_001009D0[];
extern u8 D_00100A74[];
extern u8 D_01664B28[];
extern s32 func_01660500(s32, s32, s32, s32);

s32 func_01660500(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = M(s32, a0, 0x14);
    v14 = (s32) ((u8 *) (&((struct {
        u8 pad[0x12c];
        struct {
            u8 b[88];
        } e[1];
    } *) v10)->e[*((s32 *) a1)]));
    switch (*((s32 *) ((u8 *) (&((struct {
        u8 b[4];
    } *) D_01664B28)[*((s32 *) a1)])))) {
        case 0:
            M(s32, v14, 0x8) = 40;
            M(s32, v14, 0x10) = 80;
            break;
        case 1:
            M(s32, v14, 0x8) = (M(s32, v14, 0x10) = 68);
            break;
        case 2:
            M(s32, v14, 0x8) = (M(s32, v14, 0x10) = 80);
            break;
        case 3:
            M(s32, v14, 0x8) = (M(s32, v14, 0x10) = 70);
            break;
        case 4:
            M(s32, v14, 0x8) = (M(s32, v14, 0x10) = 60);
            break;
        case 5:
            M(s32, v14, 0x8) = (M(s32, v14, 0x10) = 40);
            break;
    }
    *((s32 *) v14) = -1;
    M(s32, v14, 0x4) = 0;
    M(s32, v14, 0xc) = 0;
    (*((s32 (**)(s32, s32)) D_001009D0))(v14 + 20, a3);
    (*((s32 (**)(s32, f32, f32, f32)) D_00100A74))(v14 + 20, M(f32, a2, 0x8), M(f32, a2, 0xc), M(f32, a2, 0x10));
    (*((s32 (**)(s32, s32, s32, s32)) D_00100920))(v14 + 20, M(s32, a2, 0x14), M(s32, a2, 0x18), M(s32, a2, 0x1c));
    M(s32, v14, 0x54) = a2;
    *((s32 *) a2) = (*((s32 *) a2)) & 0xfffffffb;
    M(f32, a2, 0x20) = (M(f32, a2, 0x24) = (M(f32, a2, 0x28) = 0.0f));
    if (M(s32, a2, 0x2c)) {
        (*((s32 *) a1))++;
        func_01660500(a0, a1, M(s32, a2, 0x2c), v14 + 20);
    }
    if (M(s32, a2, 0x30)) {
        (*((s32 *) a1))++;
        func_01660500(a0, a1, M(s32, a2, 0x30), a3);
    }
}
