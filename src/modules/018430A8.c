#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00100598[];
extern u8 D_001005C4[];
extern u8 D_00100A44[];
extern u8 D_0010190C[];
extern u8 D_0010805C[];
extern u8 D_00108064[];
extern u8 D_00108070[];
extern u8 D_00108114[];
extern u8 D_001081A4[];
extern u8 D_001082F8[];
extern u8 D_0010833C[];
extern u8 D_0010836C[];
extern s32 func_018441A0(s32, s32, s32, s32);
extern s32 func_01844A00();

void func_018430A8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    f32 v18;
    s32 pad1C;
    f32 v20[4];
    f32 v30;
    f32 v34;
    f32 v38;
    s32 pad3C;
    f32 v40;
    f32 v44;
    f32 v48;
    v4 = M(s32, a0, 0x118);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v4, 0xfc)]);
    vC = (v4 + 0xd74);
    v10 = 0;
    for (; v10 < M(s32, v4, 0xef4); v10 = (v10 + 1), vC = (vC + 96)) {
        if (*(s32 *)vC <= 0) continue;
        switch (*(s32 *)vC) {
        case 1:
            if (func_018441A0(vC, (v8 + 128), (vC + 36), 0x800)) {
                (*(s32 *)vC)++;
            }
            break;
        case 2:
            if (!v10) {
                v14 = 1;
                while (v14 < M(s32, v4, 0xef4)) {
                    if (((struct { u8 pad[0xd74]; struct { s32 a; u8 p[92]; } e[1]; } *)v4)->e[v14].a == 1) break;
                    v14 = (v14 + 1);
                }
                if (v14 >= M(s32, v4, 0xef4)) {
                    (*(s32 *)vC)++;
                    M(s32, vC, 0x4) = 0;
                }
            }
            break;
        case 3:
            if (M(s32, vC, 0x4) >= 25) {
                v14 = 0;
                while (v14 < M(s32, v4, 0xef4)) {
                    ((struct { u8 pad[0xd74]; struct { s32 a; u8 p[92]; } e[1]; } *)v4)->e[v14].a = 4;
                    ((struct { u8 pad[0xd78]; struct { s32 a; u8 p[92]; } e[1]; } *)v4)->e[v14].a = 0;
                    v14 = (v14 + 1);
                }
            }
            break;
        case 4:
            if (!v10 && (M(f32, v4, 0xd68) < 1.0f)) {
                M(f32, v4, 0xd68) = (M(f32, v4, 0xd68) + 0.015625f);
                if (1.0f < M(f32, v4, 0xd68)) {
                    M(f32, v4, 0xd68) = 1.0f;
                }
            }
            v18 = (((f32)(M(s32, vC, 0x4))) / ((f32)(M(s32, vC, 0x14))));
            v20[0] = (((M(f32, vC, 0x30) - M(f32, vC, 0x24)) * v18) + M(f32, vC, 0x24));
            v20[1] = (((M(f32, vC, 0x34) - M(f32, vC, 0x28)) * v18) + M(f32, vC, 0x28));
            v20[2] = (((M(f32, vC, 0x38) - M(f32, vC, 0x2c)) * v18) + M(f32, vC, 0x2c));
            v30 = (((M(f32, vC, 0x18) - M(f32, vC, 0x30)) * v18) + M(f32, vC, 0x30));
            v34 = (((M(f32, vC, 0x1c) - M(f32, vC, 0x34)) * v18) + M(f32, vC, 0x34));
            v38 = (((M(f32, vC, 0x20) - M(f32, vC, 0x38)) * v18) + M(f32, vC, 0x38));
            M(f32, vC, 0x8) = (((v30 - v20[0]) * v18) + v20[0]);
            M(f32, vC, 0xc) = (((v34 - v20[1]) * v18) + v20[1]);
            M(f32, vC, 0x10) = (((v38 - v20[2]) * v18) + v20[2]);
            M(s32, vC, 0x3c) = ((s32)((((f32)((M(s32, vC, 0x44)) - (M(s32, vC, 0x40)))) * v18) + ((f32)(M(s32, vC, 0x40)))));
            M(s32, vC, 0x48) = ((s32)((((f32)((M(s32, vC, 0x50)) - (M(s32, vC, 0x4c)))) * v18) + ((f32)(M(s32, vC, 0x4c)))));
            if (M(s32, vC, 0x4) >= M(s32, vC, 0x14)) {
                (*(s32 *)vC)++;
            }
            break;
        case 5:
            if (!v10) {
                if (M(f32, v4, 0xd68) < 1.0f) {
                    M(f32, v4, 0xd68) = (M(f32, v4, 0xd68) + 0.015625f);
                    if (1.0f < M(f32, v4, 0xd68)) {
                        M(f32, v4, 0xd68) = 1.0f;
                    }
                } else {
                    v14 = 1;
                    while (v14 < M(s32, v4, 0xef4)) {
                        if (((struct { u8 pad[0xd74]; struct { s32 a; u8 p[92]; } e[1]; } *)v4)->e[v14].a != 5) break;
                        v14 = (v14 + 1);
                    }
                    if (v14 >= M(s32, v4, 0xef4)) {
                        (*(s32 *)vC)++;
                        M(s32, vC, 0x4) = 0;
                    }
                }
            }
            break;
        case 6:
            if (M(s32, vC, 0x4) >= 97) {
                v14 = 0;
                while (v14 < M(s32, v4, 0xef4)) {
                    (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 128, a0, func_01844A00);
                    ((struct { u8 pad[0xd74]; struct { s32 a; u8 p[92]; } e[1]; } *)v4)->e[v14].a = 7;
                    ((struct { u8 pad[0xd78]; struct { s32 a; u8 p[92]; } e[1]; } *)v4)->e[v14].a = 0;
                    v14 = (v14 + 1);
                }
            }
            break;
        case 7:
            if (!v10) {
                M(f32, vC, 0xc) = (M(f32, vC, 0xc) - 3e+01f);
            } else {
                M(f32, vC, 0x8) = (M(f32, vC, 0x8) + ((*(f32 (**)(s32))D_00100A44)(M(s32, vC, 0x3c)) * 3e+01f));
                M(f32, vC, 0x10) = (M(f32, vC, 0x10) + ((*(f32 (**)(s32))D_00100598)(M(s32, vC, 0x3c)) * 3e+01f));
            }
            if (M(s32, vC, 0x4) >= 12) {
                if (!v10) {
                    M(s32, v4, 0xd68) = 0;
                    if (*(s32 *)(*(s32 *)D_0010836C) < 101) {
                        (*(s32 (**)(s32, s32))D_001081A4)(((u8 *)v20), 1);
                        M(f32, a0, 0x8c) = v20[0];
                        M(f32, a0, 0x94) = v20[1];
                    }
                    M(Block12, a0, 128) = M(Block12, a0, 140);
                    M(s32, a0, 0xa8) = ((s32)((((double)(*(f32 (**)(f32, f32))D_0010190C)((M(f32, v8, 0x80) - M(f32, a0, 0x80)), (M(f32, v8, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
                    M(s32, vC, 0x48) = 0;
                    (*(s32 (**)(s32, s32, s32))D_00108064)(a0, v8, ((M(s32, a0, 0xa8)) + 0x8000));
                    M(s32, a0, 0x54)++;
                } else {
                    (*(s32 (**)(s32, s32, f32, s32))D_00108070)(v8, (((M(s32, vC, 0x3c)) + 0x8000) & 0xffff), 0.0f, 3);
                }
                M(s32, vC, 0x4c) = M(s32, vC, 0x50) = 0;
                M(f32, vC, 0x24) = M(f32, vC, 0x8);
                M(f32, vC, 0x28) = M(f32, vC, 0xc);
                M(f32, vC, 0x2c) = M(f32, vC, 0x10);
                M(s32, vC, 0x44) = M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, vC, 0x5c)]), 0xa8);
                v14 = (*(s32 (**)(s32, s32))D_00108114)(M(s32, vC, 0x5c), 1);
                M(f32, vC, 0x18) = (*(f32 *)v14 + ((*(f32 (**)(s32))D_00100A44)(M(s32, vC, 0x44)) * 3e+01f));
                M(f32, vC, 0x1c) = M(f32, v14, 0x4);
                M(f32, vC, 0x20) = (M(f32, v14, 0x8) + ((*(f32 (**)(s32))D_00100598)(M(s32, vC, 0x44)) * 3e+01f));
                v14 = ((s32)((((double)(*(f32 (**)(f32, f32))D_0010190C)((M(f32, vC, 0x18) - M(f32, vC, 0x8)), (M(f32, vC, 0x20) - M(f32, vC, 0x10)))) * 65536.0) / 6.283184));
                if (0x7fff >= (((M(s32, vC, 0x44)) - v14) & 0xffff)) {
                    v14 = (v14 - 0x4000);
                } else {
                    v14 = (v14 + 0x4000);
                }
                M(f32, vC, 0x30) = (M(f32, vC, 0x18) + ((*(f32 (**)(s32))D_00100A44)(v14) * 4e+02f));
                M(f32, vC, 0x34) = M(f32, vC, 0x1c);
                M(f32, vC, 0x38) = (M(f32, vC, 0x20) + ((*(f32 (**)(s32))D_00100598)(v14) * 4e+02f));
                M(s32, vC, 0x40) = ((s32)((((double)(*(f32 (**)(f32, f32))D_0010190C)((M(f32, vC, 0x30) - M(f32, vC, 0x8)), (M(f32, vC, 0x38) - M(f32, vC, 0x10)))) * 65536.0) / 6.283184));
                if (0x8000 < M(s32, vC, 0x40)) {
                    M(s32, vC, 0x40) = ((M(s32, vC, 0x40)) + (-0x10000));
                }
                if (0x8000 < M(s32, vC, 0x44)) {
                    M(s32, vC, 0x44) = ((M(s32, vC, 0x44)) + (-0x10000));
                }
                v18 = (*(f32 (**)(s32, s32))D_001005C4)((vC + 24), (vC + 36));
                M(s32, vC, 0x14) = ((s32)((v18 / (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)D_0010833C) == 12 ? M(f32, a0, 0x24c) : 0.01f)) * 1.2f)) + 1e+01f));
                (*(s32 *)vC)++;
                M(s32, vC, 0x4) = 0;
            }
            break;
        case 8:
            v18 = (((f32)(M(s32, vC, 0x4))) / ((f32)(M(s32, vC, 0x14))));
            v20[0] = (((M(f32, vC, 0x30) - M(f32, vC, 0x24)) * v18) + M(f32, vC, 0x24));
            v20[1] = (((M(f32, vC, 0x34) - M(f32, vC, 0x28)) * v18) + M(f32, vC, 0x28));
            v20[2] = (((M(f32, vC, 0x38) - M(f32, vC, 0x2c)) * v18) + M(f32, vC, 0x2c));
            v40 = (((M(f32, vC, 0x18) - M(f32, vC, 0x30)) * v18) + M(f32, vC, 0x30));
            v44 = (((M(f32, vC, 0x1c) - M(f32, vC, 0x34)) * v18) + M(f32, vC, 0x34));
            v48 = (((M(f32, vC, 0x20) - M(f32, vC, 0x38)) * v18) + M(f32, vC, 0x38));
            M(f32, vC, 0x8) = (((v40 - v20[0]) * v18) + v20[0]);
            M(f32, vC, 0xc) = (((v44 - v20[1]) * v18) + v20[1]);
            M(f32, vC, 0x10) = (((v48 - v20[2]) * v18) + v20[2]);
            M(s32, vC, 0x3c) = ((s32)((((f32)((M(s32, vC, 0x44)) - (M(s32, vC, 0x40)))) * v18) + ((f32)(M(s32, vC, 0x40)))));
            M(s32, vC, 0x48) = ((s32)((((f32)((M(s32, vC, 0x50)) - (M(s32, vC, 0x4c)))) * v18) + ((f32)(M(s32, vC, 0x4c)))));
            if (M(s32, vC, 0x4) >= M(s32, vC, 0x14)) {
                M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, vC, 0x5c)]), 0xc) = 1.0f;
                *(s32 *)vC = 0;
            }
        }
        M(f32, vC, 0x58) = (M(f32, vC, 0x58) + 0.5f);
        if (M(f32, vC, 0x58) > (((f32)((u32)(M(s32, M(s32, vC, 0x54), 0x4)))) - 1.0f)) {
            M(s32, vC, 0x58) = 0;
        }
        M(s32, vC, 0x4)++;
    }
}
