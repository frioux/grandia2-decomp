#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_00108140[];
extern u8 D_001081B4[];
extern u8 D_001082F8[];
extern s32 func_01790240(s32);
extern s32 func_017904C8(s32);
extern s32 func_017909A0();
extern s32 func_01791508(s32, s32);
extern s32 func_017915A8(s32);
extern s32 func_01791A30();
extern s32 func_01791B00();

void func_01790538(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = ((*(s32 *)D_001082F8) + ((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254));
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x48) = 0;
        M(s32, v4, 0x68) = 1;
        M(s32, a0, 0xc) = 0;
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, M(s32, a0, 0x18), func_01791A30);
        M(s32, a0, 0x8)++;
    case 1:
        func_01790240(a0);
        if (M(s32, a0, 0xc) < 33) {
            (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            (*(s32 (**)(s32, s32, f32))D_001081B4)(M(s32, a0, 0x18), 3, 1.0f);
        } else if (!(M(s32, v4, 0x68))) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        break;
    case 3:
        if (M(s32, M(s32, a0, 0x18), 0x48) == 162) {
            (*(s32 (**)(s32, s32))D_00108140)(0xb68, 0);
        }
        (*(s32 (**)(s32, s32))D_00108140)(0xb69, 0);
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 32, M(s32, a0, 0x18), func_01791B00);
        func_01791508(a0, (v8 + 128));
        M(s32, a0, 0x24) = func_017909A0;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 4:
        if (!(M(s32, v4, 0x48))) {
            M(s32, a0, 0x24) = 0;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 5:
        if (M(s32, a0, 0xc) < 32) {
            (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            (*(s32 (**)(s32, s32, f32))D_001081B4)(M(s32, a0, 0x18), 3, 1.0f);
        } else {
            (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, 1.0f);
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 6:
        if (M(s32, a0, 0xc) >= 4) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            *(s32 *)a0 = 0;
            func_017904C8(a0);
        }
        return;
    }
    func_017915A8(a0);
}
