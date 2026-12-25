#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern u8 D_00108314[];
extern s32 func_01660058(s32, s32);
extern s32 func_01660BB0(s32, s32);
extern s32 func_01661690(s32, s32);
extern s32 func_016625F8(s32);
extern s32 func_016626C8();
extern s32 func_01662F68();

void func_016611C0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v4 = 1;
        M(s32, v4, 0x10d0) = -1;
        M(s32, a0, 0xc) = 0;
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(2, 128, v8, 0);
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_01660058(a0, v4);
        if (!(*(s32 *)v4 || (M(s32, v4, 0x10d0) != -1))) {
            M(s32, v4, 0x10d0) = (*(s32 (**)(s32, s32))D_00108140)(0x65e, 0);
        }
        if (M(s32, a0, 0xc) == 64) {
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 80, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v8, 0x58)]), func_01662F68);
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        if (!((M(s32, a0, 0x8) != 2) || *(s32 *)v4)) {
            func_01660BB0(a0, v4);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, a0, 0x24) = func_016626C8;
        M(s32, v8, 0x50)++;
        M(s32, v8, 0x54) = 0;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 4:
        switch (M(s32, a0, 0xc)) {
        case 0:
            (*(s32 (**)(s32, s32))D_00108140)(0x65f, 0);
            M(s32, v4, 0x44)++;
            M(s32, v4, 0x54)++;
            M(s32, v4, 0x84)++;
            break;
        case 20:
            M(s32, v4, 0x38)++;
            M(s32, *(s32 *)D_00108314, 0x8)++;
            M(s32, v4, 0xb4)++;
            M(s32, v4, 0x120)++;
            break;
        case 180:
            (*(s32 (**)(s32, s32))D_00108140)(0x660, 0);
            break;
        case 0x110:
            M(s32, v4, 0x38)++;
            M(s32, v4, 0x44)++;
            M(s32, v4, 0x9c4)++;
            (*(s32 (**)(s32, s32))D_00108140)(0x661, 0);
            (*(s32 (**)(s32, s32))D_0010806C)(M(s32, a0, 0x18), 0);
            break;
        case 0x168:
            M(s32, a0, 0x8)++;
            break;
        }
        func_01661690(a0, v4);
        break;
    case 5:
        func_016625F8(a0);
        *(s32 *)a0 = 0;
        M(s32, a0, 0x24) = 0;
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
        break;
    }
}
