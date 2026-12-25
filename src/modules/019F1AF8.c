#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern u8 D_001082F8[];
extern s32 func_019F1410(s32);
extern s32 func_019F1ED0();
extern s32 func_019F25E0();
extern s32 func_019F27E8();
extern s32 func_019F2AC8();
extern s32 func_019F30F8();
extern s32 func_019F4640();
extern s32 func_019F5E28();
extern s32 func_019F8880();
extern s32 func_019FA7B0();
extern s32 func_019FCFC8();
extern s32 func_019FE7B0();
extern s32 func_01A00160();
extern s32 func_01A02CD8();
extern s32 func_01A04168();
extern s32 func_01A059D0();

void func_019F1AF8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (((a1 >= 64) && (a1 < 128) && (M(s32, a0, 0xc0) == 2) && (M(s32, a0, 0x74) >= 5))) {
        v8 = M(s32, a0, 0x11c);
        if (*(s32 *)v8 == *(s32 *)a0) {
            *(s32 *)v8 = 0;
        }
        func_019F1410(a0);
    }
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_019F5E28;
        return;
    case 64:
        M(s32, a0, 0xe8) = func_019F27E8;
        return;
    case 128:
        M(s32, a0, 0xe8) = func_019F1ED0;
        return;
    case 164:
        M(s32, a0, 0xe8) = func_019F25E0;
        return;
    case 165:
        v8 = M(s32, a0, 0x11c);
        vC = ((*(s32 *)D_001082F8) + ((*(s32 *)v8) * 0x254));
        if (*(s32 *)vC == 4) {
            switch (M(s32, vC, 0x74)) {
            case 0:
                M(s32, a0, 0xe8) = func_019F2AC8;
                break;
            case 1:
                M(s32, a0, 0xe8) = func_019F8880;
                break;
            case 2:
                M(s32, a0, 0xe8) = func_019FA7B0;
                break;
            case 3:
                M(s32, a0, 0xe8) = func_019FCFC8;
                break;
            case 4:
                M(s32, a0, 0xe8) = func_01A059D0;
                break;
            default:
                M(s32, a0, 0xe8) = func_019F30F8;
                break;
            }
        } else {
            switch (*(s32 *)vC) {
            case 5:
                switch (M(s32, vC, 0x74)) {
                case 0:
                    M(s32, a0, 0xe8) = func_019FE7B0;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_01A00160;
                    break;
                }
                break;
            case 6:
                switch (M(s32, vC, 0x74)) {
                case 0:
                    M(s32, a0, 0xe8) = func_01A02CD8;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_019F4640;
                    break;
                }
                break;
            case 7:
                switch (M(s32, vC, 0x74)) {
                case 0:
                    M(s32, a0, 0xe8) = func_01A04168;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_019F4640;
                    break;
                }
                break;
            }
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
}
