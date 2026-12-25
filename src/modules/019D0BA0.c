#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108074[];
extern u8 D_00108158[];
extern u8 D_001082F8[];
extern s32 func_019D0488(s32);
extern s32 func_019D0F78();
extern s32 func_019D1360();
extern s32 func_019D1588();
extern s32 func_019D19B8();
extern s32 func_019D1E18();
extern s32 func_019D29A8();
extern s32 func_019D51B0();
extern s32 func_019D7228();

void func_019D0BA0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!(((a1 < 64) || !(a1 < 128)) || ((M(s32, a0, 0xc0) != 2) || (M(s32, a0, 0x74) < 5)))) {
        func_019D0488(a0);
    }
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_019D29A8;
        vC = ((*(s32 *)D_001082F8) + 0x950);
        v8 = 0;
        while (v8 < 8) {
            if (!((M(s32, vC, 0x48) < 64) || (*(s32 *)vC == *(s32 *)a0))) {
                M(s32, vC, 0x4) = *(s32 *)a0;
                (*(s32 (**)(s32, s32, s32))D_00108074)(vC, 0x1869f, 0);
                M(s32, vC, 0x4) = 0;
            }
            v8 = (v8 + 1);
            vC = (vC + 0x254);
        }
        break;
    case 65:
        M(s32, a0, 0xe8) = func_019D1588;
        break;
    case 66:
        M(s32, a0, 0xe8) = func_019D1588;
        break;
    case 128:
        M(s32, a0, 0xe8) = func_019D0F78;
        break;
    case 164:
        M(s32, a0, 0xe8) = func_019D1360;
        break;
    case 165:
        vC = M(s32, a0, 0x11c);
        if (!((M(s32, a0, 0x74) != 1) || !((M(s32, vC, 0x4) == 4) || (M(s32, vC, 0x4) == 5)))) {
            M(s32, a0, 0xe8) = func_019D51B0;
        } else if (!((M(s32, a0, 0x74) != 1) || !((M(s32, vC, 0x4) == 1) || (M(s32, vC, 0x4) == 3)))) {
            M(s32, a0, 0xe8) = func_019D7228;
        } else if (!((M(s32, a0, 0x74) != 2) || !((M(s32, vC, 0x4) == 1) || (M(s32, vC, 0x4) == 3)))) {
            M(s32, a0, 0xe8) = func_019D51B0;
        } else {
            switch (M(s32, a0, 0x74)) {
            case 0:
                M(s32, a0, 0xe8) = func_019D19B8;
                break;
            default:
                M(s32, a0, 0xe8) = func_019D1E18;
                if (M(s32, a0, 0x78) == 20) {
                    *(s32 *)vC = 1;
                }
                break;
            }
        }
        break;
    default:
        (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
    }
}
