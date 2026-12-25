#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_00108064[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern s32 func_015B03E8(s32, s32);
extern s32 func_015B0978(s32);
extern s32 func_015B0A30();
extern s32 func_015B11D8();
extern s32 func_015B1518(s32, s32);
extern s32 func_015B1868(s32);

void func_015B0078(s32 a0) {
    s32 pad4;
    s32 v8;
    v8 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v8 = 1;
        M(s32, a0, 0xc) = 0;
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(2, 128, M(s32, a0, 0x18), 0);
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_015B03E8(a0, v8);
        if (M(s32, a0, 0xc) == 64) {
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 120, M(s32, a0, 0x18), func_015B11D8);
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (!((M(s32, a0, 0x8) != 2) || *(s32 *)v8)) {
            func_015B1868(v8);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, a0, 0x24) = func_015B0A30;
        (*(s32 (**)(s32, s32))D_00108140)(0x613, ((M(s32, v8, 0x114)) + 128));
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 4:
        func_015B1518(v8, a0);
        if (M(s32, a0, 0xc) == 40) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (M(s32, a0, 0xc) == 30) {
            (*(s32 (**)(s32, s32))D_00108140)(0x614, (((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, M(s32, a0, 0x18), 0x58)])) + 128));
        }
        if (M(s32, a0, 0xc) == M(s32, v8, 0xd8)) {
            (*(s32 (**)(s32, s32, s32))D_00108064)(M(s32, a0, 0x18), M(s32, v8, 0x114), 0);
        }
        if (M(s32, a0, 0xc) == M(s32, v8, 0x1a8)) {
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
        func_015B0978(a0);
        *(s32 *)a0 = 0;
        M(s32, a0, 0x24) = 0;
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
        break;
    }
}
