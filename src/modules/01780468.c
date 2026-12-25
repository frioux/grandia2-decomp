#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_00108088[];
extern u8 D_00108090[];
extern u8 D_00108094[];
extern u8 D_00108114[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern u8 D_00108354[];
extern u8 D_0010836C[];
extern s32 func_01780068(s32);
extern s32 func_017803B0(s32);
extern s32 func_01780B80();
extern s32 func_01782078(s32, s32);
extern s32 func_01782180(s32);
extern s32 func_01782348(s32, s32);
extern s32 func_017824A0(s32);
extern s32 func_01782AB0(s32);
extern s32 func_01782C68();
extern s32 func_01782D88();

void func_01780468(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, M(s32, a0, 0x18), 0x58)]);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x2c) = 0;
        vC = 0;
        while (vC < 2) {
            ((struct { u8 pad[100]; struct { s32 a; u8 p[32]; } e[1]; } *)v4)->e[vC].a = 0;
            vC = (vC + 1);
        }
        vC = 0;
        while (vC < 8) {
            ((struct { u8 pad[172]; struct { s32 a; u8 p[40]; } e[1]; } *)v4)->e[vC].a = 0;
            vC = (vC + 1);
        }
        if (*(s32 *)(*(s32 *)D_0010836C) == 10) {
            M(f32, v4, 0x28) = 0.5f;
        } else {
            M(f32, v4, 0x28) = 1.0f;
        }
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, M(s32, a0, 0x18), func_01782C68);
        M(s32, v4, 0x20c) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01780068(a0);
        if (!(M(s32, v4, 0x20c) || (M(s32, a0, 0xc) < 49))) {
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        if (*(s32 *)(*(s32 *)D_0010836C) == 8) {
            (*(s32 (**)(s32, s32))D_00108140)(0x78d, 0);
        }
        (*(s32 (**)(s32, s32))D_00108140)(0x7cb, 0);
        (*(s32 (**)(s32))D_00108094)(0);
        (*(s32 (**)(f32, f32, f32))D_00108088)(0.0f, 0.0f, 0.0f);
        *(s32 *)(*(s32 *)D_00108354) = 0;
        vC = 0;
        while (vC < 12) {
            M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x8)) & (-5));
            vC = (vC + 1);
        }
        func_01782078(a0, (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)(M(s32, a0, 0x18)), 1));
        M(s32, a0, 0x24) = func_01780B80;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 3:
        if (M(s32, a0, 0xc) >= 201) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 0x200, M(s32, a0, 0x18), func_01782D88);
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        break;
    case 5:
        (*(s32 (**)(s32, s32))D_00108140)(0x78e, 0);
        func_01782348(a0, (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)(M(s32, a0, 0x18)), 1));
        vC = 0;
        while (vC < 2) {
            ((struct { u8 pad[100]; struct { s32 a; u8 p[32]; } e[1]; } *)v4)->e[vC].a++;
            vC = (vC + 1);
        }
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 6:
        if (!(M(s32, v4, 0x2c))) {
            M(s32, a0, 0x24) = 0;
            (*(s32 (**)(s32, s32))D_0010806C)(M(s32, a0, 0x18), 0);
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
            (*(s32 (**)(s32, u32, s32, s32))D_00108090)(1, 0xffffffc0, 0xffc040, 64);
            (*(s32 (**)(s32))D_00108094)(1);
            (*(s32 (**)(f32, f32, f32))D_00108088)(1.0f, 1.0f, 1.0f);
            vC = 0;
            while (vC < 12) {
                M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x8)) | 4);
                vC = (vC + 1);
            }
            *(f32 *)(*(s32 *)D_00108354) = 1.0f;
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) >= 33) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            *(s32 *)a0 = 0;
            func_017803B0(a0);
        }
        return;
    }
    func_01782180(a0);
    func_017824A0(a0);
    func_01782AB0(a0);
}
