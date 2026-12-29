#include "common.h"
#include "btl_slots.h"

struct F { u8 p[0x34]; f32 m; };
#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_016218C0(s32 a0) {
    s32 v4;
    s32 v8;
    v8 = (a0 + 52);
    M(s32, a0, 0x11c) = ((M(s32, v8, 0x24)) / (M(s32, v8, 0x28)));
    M(s32, a0, 0x120) = ((M(s32, v8, 0x2c)) / (M(s32, v8, 0x30)));
    M(s32, a0, 0x124) = ((s32)((M(f32, v8, 0x34) / ((f32)(M(s32, v8, 0x38)))) * 256.0f));
    M(s32, a0, 0x128) = ((s32)((M(f32, v8, 0x3c) / ((f32)(M(s32, v8, 0x40)))) * 256.0f));
    M(s32, a0, 0x12c) = ((s32)((M(f32, v8, 0x44) / ((f32)(M(s32, v8, 0x48)))) * 256.0f));
    M(s32, a0, 0x130) = ((s32)((M(f32, v8, 0x4c) / ((f32)(M(s32, v8, 0x50)))) * 256.0f));
    M(s32, a0, 0x134) = ((s32)((M(f32, v8, 0x6c) / ((f32)(M(s32, v8, 0x70)))) * 256.0f));
    M(s32, a0, 0x138) = ((M(s32, v8, 0x94)) / (M(s32, v8, 0x98)));
    M(s32, a0, 0x1ac) = ((((M(s32, v8, 0xa4)) + (M(s32, v8, 0xc4))) + (M(s32, v8, 0xc8))) + 10);
    v4 = 0;
    while (v4 < 4) {
        ((struct { u8 pad[0x13c]; struct { f32 a; u8 p[24]; } e[1]; } *)a0)->e[v4].a = (M(f32, M(s32, a0, 0x114), 0x80) + ((struct F *)a0)->m * (v4 & 1 ? -1.0f : 1.0f));
        ((struct { u8 pad[0x140]; struct { f32 a; u8 p[24]; } e[1]; } *)a0)->e[v4].a = 0.2f;
        ((struct { u8 pad[0x144]; struct { f32 a; u8 p[24]; } e[1]; } *)a0)->e[v4].a = (M(f32, M(s32, a0, 0x114), 0x88) + ((struct F *)a0)->m * (v4 & 2 ? -1.0f : 1.0f));
        ((struct { u8 pad[0x148]; struct { f32 a; u8 p[24]; } e[1]; } *)a0)->e[v4].a = (v4 & 1 ? 0.0f : 1.0f);
        ((struct { u8 pad[0x14c]; struct { f32 a; u8 p[24]; } e[1]; } *)a0)->e[v4].a = (v4 & 2 ? 0.0f : 1.0f);
        ((struct { u8 pad[0x150]; struct { s32 a; u8 p[24]; } e[1]; } *)a0)->e[v4].a = 0;
        ((struct { u8 pad[0x154]; struct { s32 a; u8 p[24]; } e[1]; } *)a0)->e[v4].a = 0;
        v4 = (v4 + 1);
    }
    M(s32, a0, 0x1b0) = ((s32)((((f32)syRand()) / 32768.0f) * 65535.0f));
    M(s32, a0, 0x1b4) = ((s32)((((f32)syRand()) / 32768.0f) * 65535.0f));
    M(s32, a0, 0x1b8) = ((s32)((((f32)syRand()) / 32768.0f) * 65535.0f));
}
