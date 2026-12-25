#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108164[];
extern s32 func_010606F8();
extern s32 func_01063528();
extern s32 func_01065E98();
extern s32 func_01067D10();

void func_010600D0(s32 a0, s32 a1) {
    switch (a1) {
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 85:
            M(s32, a0, 0xe8) = func_010606F8;
            break;
        case 86:
            M(s32, a0, 0xe8) = func_01063528;
            break;
        case 87:
            M(s32, a0, 0xe8) = func_01065E98;
            break;
        case 88:
            M(s32, a0, 0xe8) = func_01067D10;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
}
