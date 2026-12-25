#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern u8 D_001082F8[];
extern u8 D_0010837C[];
extern s32 func_019A1088(s32);
extern s32 func_019A17E8();
extern s32 func_019A1EF8();
extern s32 func_019A2100();
extern s32 func_019A23E0();
extern s32 func_019A2EE0();
extern s32 func_019A3CC0();
extern s32 func_019A48D8();
extern s32 func_019A6BE0();
extern s32 func_019A7B60();
extern s32 func_019AA158();

void func_019A1510(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (((a1 >= 64) && (a1 < 128))) {
        v8 = M(s32, a0, 0x11c);
        if (((M(s32, a0, 0xc0) == 2) && (M(s32, a0, 0x74) >= 5))) {
            if (*(s32 *)v8 == *(s32 *)a0) {
                *(s32 *)v8 = 0;
            }
            func_019A1088(a0);
        }
        if (a1 == 66) {
            M(s32, v8, 0xc) = 1;
        }
    }
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_019A48D8;
        break;
    case 64:
        M(s32, a0, 0xe8) = func_019A2100;
        break;
    case 128:
        M(s32, a0, 0xe8) = func_019A17E8;
        break;
    case 164:
        M(s32, a0, 0xe8) = func_019A1EF8;
        break;
    case 165:
        v8 = M(s32, a0, 0x11c);
        vC = ((*(s32 *)D_001082F8) + ((*(s32 *)v8) * 0x254));
        if (*(s32 *)vC == 4) {
            switch (M(s32, vC, 0x74)) {
            case 1:
                if (!*(s32 *)(*(s32 *)D_0010837C)) {
                    M(s32, a0, 0xe8) = func_019AA158;
                } else {
                    M(s32, a0, 0xe8) = func_019A2EE0;
                }
                break;
            case 2:
                M(s32, a0, 0xe8) = func_019A6BE0;
                break;
            case 3:
                M(s32, a0, 0xe8) = func_019A7B60;
                break;
            default:
                M(s32, a0, 0xe8) = func_019A23E0;
                break;
            }
        } else {
            M(s32, a0, 0xe8) = func_019A3CC0;
        }
        break;
    default:
        (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
    }
}
