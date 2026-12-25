#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern u8 D_001082F8[];
extern s32 func_01931000(s32);
extern s32 func_01931E10();
extern s32 func_019325F8();
extern s32 func_01932850();
extern s32 func_01932B98();
extern s32 func_01933D70();
extern s32 func_01934D38();
extern s32 func_01935458();
extern s32 func_01936290();
extern s32 func_01938A68();
extern s32 func_0193AEC8();
extern s32 func_0193DD28();

void func_019319F8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (((a1 >= 64) && (a1 < 128))) {
        v8 = M(s32, a0, 0x11c);
        if (((M(s32, a0, 0xc0) == 2) && (M(s32, a0, 0x74) >= 5))) {
            if (*(s32 *)v8 == *(s32 *)a0) {
                *(s32 *)v8 = 0;
            }
            func_01931000(a0);
        }
        if (a1 == 66) {
            M(s32, v8, 0x10) = 1;
        }
    }
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_01936290;
        return;
    case 64:
        M(s32, a0, 0xe8) = func_01932850;
        return;
    case 128:
        M(s32, a0, 0xe8) = func_01931E10;
        return;
    case 164:
        M(s32, a0, 0xe8) = func_019325F8;
        return;
    case 165:
        v8 = M(s32, a0, 0x11c);
        vC = ((*(s32 *)D_001082F8) + ((*(s32 *)v8) * 0x254));
        if (M(s32, vC, 0x74) >= 5) {
            M(s32, vC, 0x74) = 0;
        }
        if (*(s32 *)vC == 4) {
            if (M(s32, v8, 0x18) >= 3) {
                switch (M(s32, vC, 0x74)) {
                case 0:
                    M(s32, a0, 0xe8) = func_01932B98;
                    break;
                case 1:
                    M(s32, a0, 0xe8) = func_01938A68;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_01933D70;
                    break;
                }
            } else if (M(s32, v8, 0x18) == 1) {
                switch (M(s32, vC, 0x74)) {
                case 0:
                    M(s32, a0, 0xe8) = func_01932B98;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_01933D70;
                    break;
                }
            } else {
                switch (M(s32, vC, 0x74)) {
                case 0:
                    M(s32, a0, 0xe8) = func_01932B98;
                    break;
                case 1:
                    M(s32, a0, 0xe8) = func_0193AEC8;
                    break;
                case 2:
                    M(s32, a0, 0xe8) = func_0193DD28;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_01933D70;
                    break;
                }
            }
        } else {
            switch (*(s32 *)vC) {
            case 5:
                M(s32, a0, 0xe8) = func_01934D38;
                break;
            case 6:
                M(s32, a0, 0xe8) = func_01935458;
                if (M(s32, vC, 0x78) == 20) {
                    M(s32, v8, 0xc) = 1;
                }
                break;
            }
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
}
