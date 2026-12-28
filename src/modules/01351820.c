#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];
extern u8 D_00100A4C[];
extern u8 D_001080C0[];
extern u8 D_001080D4[];
extern u8 D_001080DC[];
extern u8 D_001080E0[];
extern u8 D_00108138[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern s32 func_013520A8(s32);

void func_01351820(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    v4 = M(s32, a0, 0x118);
    M(f32, v4, 0x3c) = (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]), 0x80) - ((*(f32 (**)(s32))D_00100A44)(M(s32, a0, 0xa8)) * 1e+01f));
    M(f32, v4, 0x40) = (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]), 0x88) - ((*(f32 (**)(s32))D_00100598)(M(s32, a0, 0xa8)) * 1e+01f));
    M(s32, v4, 0x44) = 1;
    M(s32, v4, 0x48) = 1;
    M(s32, v4, 0x4c) = 0;
    v8 = 1;
    vC = 0;
    while (vC < 12) {
        if (((*(s32 *)(*(s32 *)D_00108338)) & v8)) {
            ((struct { u8 pad[112]; struct { f32 a; } e[1]; } *)v4)->e[vC].a = (*(f32 (**)(f32))D_00100A4C)((((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x80) - M(f32, v4, 0x3c)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x80) - M(f32, v4, 0x3c))) + ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x88) - M(f32, v4, 0x40)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x88) - M(f32, v4, 0x40)))));
        } else {
            ((struct { u8 pad[112]; struct { f32 a; } e[1]; } *)v4)->e[vC].a = -1.0f;
        }
        vC = (vC + 1);
        v8 = (v8 << 1);
    }
    func_013520A8(a0);
    vC = 0;
    while (vC < 5) {
        M(f32, ((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x8) = M(f32, ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x8) = M(f32, v4, 0x3c);
        M(f32, ((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x10) = M(f32, ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0x10) = M(f32, v4, 0x40);
        M(s32, ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0xc) = 0;
        M(f32, ((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[vC].a, 0xc) = 0.1f;
        vC = (vC + 1);
    }
    M(s32, v4, 0xac) = (*(s32 (**)(s32))D_001080C0)(0x50000);
    (*(s32 (**)(s32, f32, f32, f32))D_001080D4)(M(s32, v4, 0xac), M(f32, v4, 0x3c), 1e+02f, M(f32, v4, 0x40));
    (*(s32 (**)(s32, f32, f32, f32, f32))D_001080DC)(M(s32, v4, 0xac), 1.0f, 3.0f, 1.0f, 0.6f);
    (*(s32 (**)(s32, f32, f32))D_001080E0)(M(s32, v4, 0xac), 2e+02f, 1e+03f);
    (*(s32 (**)(s32))D_00108138)(M(s32, v4, 0xac));
    M(s32, v4, 0xb0) = 0;
    v10[0] = M(f32, v4, 0x3c);
    *(s32 *)&v10[1] = 0;
    v10[2] = M(f32, v4, 0x40);
    (*(s32 (**)(s32, s32))D_00108140)(0x5fb, ((u8 *)v10));
}
