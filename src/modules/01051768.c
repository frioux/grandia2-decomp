#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001005C4[];
extern u8 D_00100A44[];
extern u8 D_00100AA4[];
extern u8 D_0010806C[];
extern u8 D_00108114[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern s32 func_01052030(s32);

void func_01051768(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 36);
    if (*(s32 *)v8 <= 0) return;
    vC = 3;
    while (vC > 0) {
        ((struct { u8 pad[68]; struct { f32 a; u8 p[28]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[68]; struct { f32 a; u8 p[28]; } e[1]; } *)v8)->e[(vC - 1)].a;
        ((struct { u8 pad[72]; struct { f32 a; u8 p[28]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[72]; struct { f32 a; u8 p[28]; } e[1]; } *)v8)->e[(vC - 1)].a;
        ((struct { u8 pad[76]; struct { f32 a; u8 p[28]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[76]; struct { f32 a; u8 p[28]; } e[1]; } *)v8)->e[(vC - 1)].a;
        ((struct { u8 pad[84]; struct { s32 a; u8 p[28]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[84]; struct { s32 a; u8 p[28]; } e[1]; } *)v8)->e[(vC - 1)].a;
        ((struct { u8 pad[96]; struct { f32 a; u8 p[28]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[96]; struct { f32 a; u8 p[28]; } e[1]; } *)v8)->e[(vC - 1)].a;
        ((struct { u8 pad[88]; struct { s32 a; u8 p[28]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[88]; struct { s32 a; u8 p[28]; } e[1]; } *)v8)->e[(vC - 1)].a;
        ((struct { u8 pad[92]; struct { s32 a; u8 p[28]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[92]; struct { s32 a; u8 p[28]; } e[1]; } *)v8)->e[(vC - 1)].a;
        ((struct { u8 pad[80]; struct { f32 a; u8 p[28]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[80]; struct { f32 a; u8 p[28]; } e[1]; } *)v8)->e[(vC - 1)].a;
        vC = (vC - 1);
    }
    M(f32, v8, 0x44) = M(f32, v8, 0x10);
    M(f32, v8, 0x48) = M(f32, v8, 0x14);
    M(f32, v8, 0x4c) = M(f32, v8, 0x18);
    M(s32, v8, 0x54) = M(s32, v8, 0x38);
    M(f32, v8, 0x60) = M(f32, v8, 0xc);
    M(s32, v8, 0x58) = M(s32, v8, 0x3c);
    M(s32, v8, 0x5c) = M(s32, v8, 0x40);
    M(f32, v8, 0x50) = M(f32, v8, 0x34);
    switch (*(s32 *)v8) {
    case 1:
        vC = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 35);
        M(f32, v8, 0x10) = *(f32 *)vC;
        M(f32, v8, 0x14) = (M(f32, vC, 0x4) + 2e+01f);
        M(f32, v8, 0x18) = M(f32, vC, 0x8);
        break;
    case 2:
        vC = (*(s32 (**)(s32, s32))D_00108114)(M(s32, a0, 0x58), 1);
        M(f32, v8, 0x1c) = (*(f32 *)vC - M(f32, v8, 0x10));
        M(f32, v8, 0x20) = (M(f32, vC, 0x4) - M(f32, v8, 0x14));
        M(f32, v8, 0x24) = (M(f32, vC, 0x8) - M(f32, v8, 0x18));
        (*(s32 (**)(s32))D_00100AA4)((v8 + 28));
        M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) * 15.0f);
        M(f32, v8, 0x20) = (M(f32, v8, 0x20) * 15.0f);
        M(f32, v8, 0x24) = (M(f32, v8, 0x24) * 15.0f);
        M(f32, v8, 0x28) = ((*(f32 (**)(s32, s32))D_001005C4)(vC, (v8 + 16)) - M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]), 0x70));
        M(f32, v8, 0x2c) = M(f32, v8, 0x28);
        if (2e+02f < M(f32, v8, 0x28)) {
            M(f32, v8, 0x30) = 2e+02f;
        } else {
            M(f32, v8, 0x30) = ((M(f32, v8, 0x28) / 2e+02f) * 2e+02f);
        }
        (*(s32 *)v8)++;
    case 3:
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + M(f32, v8, 0x1c));
        M(f32, v8, 0x14) = (M(f32, v8, 0x14) + M(f32, v8, 0x20));
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) + M(f32, v8, 0x24));
        M(f32, v8, 0x2c) = (M(f32, v8, 0x2c) - 15.0f);
        M(s32, v8, 0x3c) = ((M(s32, v8, 0x3c)) + 0x1700);
        if (M(f32, v8, 0x2c) <= 0.0f) {
            (*(s32 (**)(s32, s32))D_00108140)(0x373, (v8 + 16));
            (*(s32 (**)(s32, s32))D_00108140)(0x374, (v8 + 16));
            M(f32, v8, 0x2c) = M(f32, v8, 0x28) = 0.0f;
            (*(s32 (**)(s32, s32))D_0010806C)(a0, 0);
            func_01052030(a0);
            M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) * -0.5f);
            M(f32, v8, 0x20) = 8.0f;
            M(f32, v8, 0x24) = (M(f32, v8, 0x24) * -0.5f);
            *(s32 *)v8 = 4;
        }
        if (0.0f < M(f32, v8, 0x28)) {
            M(f32, v8, 0x34) = ((*(f32 (**)(s32))D_00100A44)(((s32)((M(f32, v8, 0x2c) / M(f32, v8, 0x28)) * 32768.0f))) * M(f32, v8, 0x30));
        } else {
            M(s32, v8, 0x34) = 0;
        }
        break;
    case 4:
        M(s32, v8, 0x3c) = ((M(s32, v8, 0x3c)) - 0x900);
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + M(f32, v8, 0x1c));
        M(f32, v8, 0x14) = (M(f32, v8, 0x14) + M(f32, v8, 0x20));
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) + M(f32, v8, 0x24));
        M(f32, v8, 0x20) = (M(f32, v8, 0x20) - 1.0f);
        if (M(f32, v8, 0x14) < 1e+01f) {
            M(f32, v8, 0x20) = (M(f32, v8, 0x20) * -0.75f);
            M(f32, v8, 0x14) = (2e+01f - M(f32, v8, 0x14));
        }
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.03125f);
        if (M(f32, v8, 0x8) <= 0.0f) {
            *(s32 *)v8 = 0;
        }
        break;
    }
    M(s32, v8, 0x4)++;
}
