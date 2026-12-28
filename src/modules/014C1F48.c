#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_001082F8[];
extern u8 D_00108314[];
extern s32 func_014C0198(s32, s32);
extern s32 func_014C0600(s32);
extern s32 func_014C10E8(s32, s32);
extern s32 func_014C13C8(s32, s32);
extern s32 func_014C1B10(s32, s32);
extern s32 func_014C2938();
extern s32 func_014C3398();
extern s32 func_014C3618();

void func_014C1F48(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v4 = 1;
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(2, 128, v8, 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_014C0198(a0, v4);
        if (!(*(s32 *)v4)) {
            func_014C1B10(a0, v4);
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) >= 64) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            if (M(s32, v4, 0x44) == 1) {
                M(s32, *(s32 *)D_00108314, 0x10) = a0;
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 120, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v8, 0x58)]), func_014C3398);
            } else {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 120, 0, 0);
            }
            M(s32, a0, 0x24) = func_014C2938;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
    case 4:
        func_014C10E8(a0, v4);
        if (M(s32, a0, 0x8) == 4) {
            (((struct { u8 pad[0x250]; struct { s32 a; u8 p[136]; } e[1]; } *)v4)->e[func_014C13C8(a0, v4)].a)++;
            if (M(s32, v4, 0x44) >= 2) {
                M(s32, *(s32 *)D_00108314, 0x10) = a0;
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, ((M(s32, v4, 0x44)) * 80), (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v8, 0x58)]), func_014C3618);
            }
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
        func_014C10E8(a0, v4);
        if (!(M(s32, v4, 0x48))) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 6:
        if (M(s32, a0, 0xc) == 10) {
            func_014C0600(a0);
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
        }
        break;
    }
}
