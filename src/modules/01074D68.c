#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[13]; } Block52;

extern u8 D_00100598[];
extern u8 D_00100A44[];
extern u8 D_00100A4C[];
extern u8 D_001080C0[];
extern u8 D_001080D4[];
extern u8 D_001080DC[];
extern u8 D_001080E0[];
extern u8 D_00108138[];
extern u8 D_00108234[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern s32 func_01075680(s32);

void func_01074D68(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    M(f32, v4, 0x88) = (M(f32, a0, 0x80) + ((*(f32 (**)(s32))D_00100A44)(M(s32, a0, 0xa8)) * 8e+01f));
    M(f32, v4, 0x8c) = (M(f32, a0, 0x88) + ((*(f32 (**)(s32))D_00100598)(M(s32, a0, 0xa8)) * 8e+01f));
    M(s32, v4, 0x90) = 1;
    M(s32, v4, 0xcc) = 1;
    M(s32, v4, 0xd0) = 0;
    v8 = 1;
    vC = 0;
    while (vC < 12) {
        if (((*(s32 *)(*(s32 *)D_00108338)) & v8)) {
            ((struct { u8 pad[0x12c]; struct { f32 a; } e[1]; } *)v4)->e[vC].a = (*(f32 (**)(f32))D_00100A4C)((((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x80) - M(f32, v4, 0x88)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x80) - M(f32, v4, 0x88))) + ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x88) - M(f32, v4, 0x8c)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x88) - M(f32, v4, 0x8c)))));
        } else {
            ((struct { u8 pad[0x12c]; struct { f32 a; } e[1]; } *)v4)->e[vC].a = -1.0f;
        }
        vC = (vC + 1);
        v8 = (v8 << 1);
    }
    func_01075680(a0);
    vC = 0;
    while (vC < 12) {
        M(f32, ((struct { u8 pad[64]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x8) = M(f32, ((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x8) = M(f32, v4, 0x88);
        M(f32, ((struct { u8 pad[64]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x10) = M(f32, ((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x10) = M(f32, v4, 0x8c);
        M(s32, ((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0xc) = 0;
        M(f32, ((struct { u8 pad[64]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0xc) = 0.1f;
        vC = (vC + 1);
    }
    vC = M(s32, a0, 0x120);
    v8 = M(s32, vC, 0x28);
    M(Block52, v4, 148) = *(Block52 *)((*(s32 (**)(s32, s32))D_00108234)(M(s32, a0, 0x20), ((u8 *)&v8)));
    M(s32, v4, 0xc4) = 0;
    M(s32, v4, 0x94) = ((M(s32, v4, 0x94)) & 0xfffffff8);
    M(f32, v4, 0x9c) = M(f32, v4, 0x88);
    M(f32, v4, 0xa0) = 1.4e+02f;
    M(f32, v4, 0xa4) = M(f32, v4, 0x8c);
    M(s32, v4, 0xa8) = 0x8000;
    M(s32, v4, 0xac) = ((M(s32, a0, 0xa8)) + 0x4000);
    M(s32, v4, 0xb0) = 0;
    M(s32, v4, 0xc8) = 3;
    M(s32, v4, 0x15c) = (*(s32 (**)(s32))D_001080C0)(0x50000);
    (*(s32 (**)(s32, f32, f32, f32))D_001080D4)(M(s32, v4, 0x15c), M(f32, v4, 0x88), 1e+02f, M(f32, v4, 0x8c));
    (*(s32 (**)(s32, f32, f32, f32, f32))D_001080DC)(M(s32, v4, 0x15c), 1.0f, 3.0f, 1.0f, 0.6f);
    (*(s32 (**)(s32, f32, f32))D_001080E0)(M(s32, v4, 0x15c), 8e+02f, 2e+03f);
    (*(s32 (**)(s32))D_00108138)(M(s32, v4, 0x15c));
    M(s32, v4, 0x160) = 0;
}
