#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern u8 D_00108314[];
extern s32 func_016B0068(s32, s32);
extern s32 func_016B0410(s32);
extern s32 func_016B04D8(s32, s32);
extern s32 func_016B13D0(s32, s32);
extern s32 func_016B2F98();
extern s32 func_016B31C8();

void func_016B0F90(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    M(s32, v4, 0x4)++;
    M(s32, v4, 0xec)++;
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v4 = 1;
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(2, 128, v8, 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_016B0068(a0, v4);
        if (!(*(s32 *)v4)) {
            func_016B04D8(a0, v4);
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) >= 64) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, *(s32 *)D_00108314, 0x10) = a0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 120, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v8, 0x58)]), func_016B31C8);
            M(s32, a0, 0x24) = func_016B2F98;
            *(s32 *)v4 = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
    case 4:
        if (M(s32, a0, 0x8) < 4) {
            func_016B13D0(a0, v4);
            break;
        } else {
            vC = 0;
            while (vC < 12) {
                ((struct { u8 pad[0x168]; struct { s32 a; u8 p[164]; } e[1]; } *)v4)->e[vC].a = 1;
                ((struct { u8 pad[0x948]; struct { s32 a; u8 p[164]; } e[1]; } *)v4)->e[vC].a = 1;
                vC = (vC + 1);
            }
            M(s32, v4, 0x1128)++;
            (*(s32 (**)(s32, s32))D_00108140)(0x681, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
    case 5:
        func_016B13D0(a0, v4);
        break;
    case 6:
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 7:
        func_016B13D0(a0, v4);
        if (M(s32, a0, 0xc) == 30) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 128, 0, 0);
            (*(s32 (**)(s32, s32))D_0010806C)(v8, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 8:
        if (M(s32, a0, 0xc) == 64) {
            M(s32, a0, 0x24) = 0;
            func_016B0410(a0);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    }
}
