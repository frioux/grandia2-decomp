#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_01820F10(s32);
extern s32 func_01821360();
extern s32 func_01821F20();
extern s32 func_01822BA0();

void func_01821210(s32 a0, s32 a1) {
    if (((a1 >= 64) && (a1 < 128) && (M(s32, a0, 0xc0) == 2) && (M(s32, a0, 0x74) >= 5))) {
        M(s32, M(s32, a0, 0x11c), 0x110)--;
        func_01820F10(a0);
    }
    switch (a1) {
    case 128:
        M(s32, a0, 0xe8) = func_01821360;
        break;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = func_01821F20;
            break;
        default:
            M(s32, a0, 0xe8) = func_01822BA0;
            break;
        }
        break;
    default:
        (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
    }
}
