#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080C0[];
extern u8 D_001080D4[];
extern u8 D_001080DC[];
extern u8 D_001080E0[];

void func_0100D000(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    M(s32, v4, 0x6c) = 1;
    M(s32, v4, 0xec) = 1;
    M(s32, v4, 0xf0) = 0;
    v8 = 0;
    while (v8 < 10) {
        M(f32, ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v8].a, 0x8) = M(f32, ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v8].a, 0x10) = 0.0f;
        M(f32, ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v8].a, 0xc) = 0.1f;
        v8 = (v8 + 1);
    }
    M(s32, v4, 0x70) = (*(s32 (**)(s32))D_001080C0)(0x10000);
    (*(s32 (**)(s32, f32, f32, f32))D_001080D4)(M(s32, v4, 0x70), 0.0f, -1e+03f, 0.0f);
    (*(s32 (**)(s32, f32, f32, f32, f32))D_001080DC)(M(s32, v4, 0x70), 1.0f, 4.0f, 1.5f, 0.6f);
    (*(s32 (**)(s32, f32, f32))D_001080E0)(M(s32, v4, 0x70), 3e+03f, 4e+03f);
    M(s32, v4, 0x74) = 0;
}
