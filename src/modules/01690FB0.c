#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[4]; } Block16;

extern u8 D_00100598[];
extern u8 D_00101970[];
extern u8 D_0010806C[];
extern u8 D_00108090[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern s32 func_01691B30(s32, s32);

void func_01690FB0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    M(Block16, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a1, 0x8)]), 16) = M(Block16, a1, 0x14c);
    switch (*(s32 *)a1) {
    case 0:
        M(s32, a1, 0x4) = 0;
        break;
    case 1:
        func_01691B30(a0, a1);
        M(f32, a1, 0x1760) = (((f32)(M(s32, a1, 0x4))) / 6e+01f);
        if (M(s32, a1, 0x4) == 60) {
            M(s32, a1, 0x4) = 0;
            (*(s32 *)a1)++;
        }
        break;
    case 2:
        func_01691B30(a0, a1);
        M(f32, a1, 0x1760) = 1.0f;
        break;
    case 3:
        M(s32, a1, 0x75c)++;
        M(s32, a1, 0x150) = 0;
        M(f32, a1, 0x154) = 1.0f;
        M(f32, a1, 0x158) = 1.0f;
        M(s32, a1, 0x4) = 0;
        (*(s32 *)a1)++;
    case 4:
        func_01691B30(a0, a1);
        if (M(s32, a1, 0x4) <= ((M(s32, a1, 0x175c)) * 4)) {
            M(f32, a1, 0x14c) = ((((f32)(M(s32, a1, 0x4))) / ((f32)((M(s32, a1, 0x175c)) * 4))) * 0.2f);
            if (M(s32, a1, 0x4) == ((M(s32, a1, 0x175c)) * 4)) {
                (*(s32 *)a1)++;
            }
        }
        break;
    case 5:
        func_01691B30(a0, a1);
        break;
    case 6:
        M(s32, a1, 0x4) = 0;
        (*(s32 *)a1)++;
    case 7:
        func_01691B30(a0, a1);
        if (M(s32, a1, 0x4) == 60) {
            (*(s32 (**)(s32, s32))D_0010806C)(M(s32, a0, 0x18), 0);
            (*(s32 (**)(s32, u32, s32, s32))D_00108090)(1, 0x80ffffff, 0xffffff, 30);
            vC = (s32)((u8 *)&((struct { u8 pad[0x75c]; struct { u8 b[32]; } e[1]; } *)a1)->e[M(s32, a1, 0x175c)]);
            v8 = (a1 + 0x75c);
            while ((u32)v8 < vC) {
                (*(s32 *)v8)++;
                v8 = (v8 + 32);
            }
            M(s32, a1, 0x4) = 0;
            (*(s32 *)a1)++;
        }
        break;
    case 8:
        func_01691B30(a0, a1);
        if (M(s32, a1, 0x4) < 61) {
            M(f32, a1, 0x1760) = M(f32, a1, 0x14c) = (1.0f - (((f32)(M(s32, a1, 0x4))) / 6e+01f));
            if (M(s32, a1, 0x4) == 60) {
                M(s32, a0, 0x8)++;
                (*(s32 *)a1)++;
            }
        }
        break;
    }
    v8 = (a1 + 0x75c);
    vC = (a1 + 0x15c);
    while ((u32)vC < v8) {
        M(s32, vC, 0x4)++;
        switch (*(s32 *)vC) {
        case 0:
            break;
        case 1:
            M(s32, vC, 0x4) = 0;
            (*(s32 *)vC)++;
            break;
        case 2:
            if (M(s32, vC, 0x4) < 97) {
                M(f32, vC, 0x8) = (*(f32 (**)(s32))D_00100598)((((M(s32, vC, 0x4)) * 0x4000) / 96));
                if (M(s32, vC, 0x4) < 17) {
                    M(f32, vC, 0xc) = (((((f32)(M(s32, vC, 0x4))) / 16.0f) * 0.7f) + 0.3f);
                } else {
                    M(f32, vC, 0xc) = ((((f32)(M(s32, vC, 0x4))) / 32.0f) + 0.5f);
                    if (M(s32, vC, 0x4) == 96) {
                        *(s32 *)vC = 0;
                    }
                }
            }
            break;
        }
        vC = (vC + 24);
    }
    vC = (a1 + 0x75c);
    v8 = (s32)((u8 *)&((struct { u8 pad[0x75c]; struct { u8 b[32]; } e[1]; } *)a1)->e[M(s32, a1, 0x175c)]);
    while ((u32)vC < v8) {
        M(s32, vC, 0x4)++;
        switch (*(s32 *)vC) {
        case 0:
            break;
        case 1:
            (*(s32 (**)(s32, s32))D_00108140)(0x675, (vC + 28));
            M(s32, vC, 0x4) = 0;
            (*(s32 *)vC)++;
        case 2:
            if (M(s32, vC, 0x4) < 61) {
                v10 = (((f32)(M(s32, vC, 0x4))) / 6e+01f);
                M(f32, vC, 0x8) = v10;
                if ((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) <= 0.1f) {
                    M(f32, vC, 0xc) = ((((M(f32, M(s32, vC, 0x1c), 0xc) / 5e+01f) * 1.5f) * 1.3f) * v10);
                    M(s32, vC, 0x10) = ((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 65536.0f));
                    M(s32, vC, 0x14) = ((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 65536.0f));
                    M(s32, vC, 0x18) = ((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 65536.0f));
                }
                if (!((M(s32, vC, 0x4) != 4) || ((vC + 32) == v8))) {
                    (*(s32 *)(vC + 32))++;
                } else if (M(s32, vC, 0x4) == 60) {
                    M(f32, vC, 0xc) = ((((M(f32, M(s32, vC, 0x1c), 0xc) / 5e+01f) * 1.5f) * 1.3f) * v10);
                    M(s32, vC, 0x10) = ((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 65536.0f));
                    M(s32, vC, 0x14) = ((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 65536.0f));
                    M(s32, vC, 0x18) = ((s32)((((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f) * 65536.0f));
                    M(s32, vC, 0x4) = 0;
                    (*(s32 *)vC)++;
                    if ((vC + 32) == v8) {
                        M(s32, a1, 0x4) = 0;
                        (*(s32 *)a1)++;
                    }
                }
            }
            break;
        case 3:
            break;
        case 4:
            M(s32, vC, 0x4) = 0;
            (*(s32 *)vC)++;
        case 5:
            if (M(s32, vC, 0x4) < 61) {
                M(f32, vC, 0x8) = (1.0f - (((f32)(M(s32, vC, 0x4))) / 6e+01f));
                if (!((M(s32, vC, 0x4) != 60) || ((vC + 32) != v8))) {
                    *(s32 *)vC = 0;
                }
            }
        }
        vC = (vC + 32);
    }
}
