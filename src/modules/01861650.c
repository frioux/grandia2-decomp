#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_01860F10(s32, s32);
extern s32 func_01861800();
extern s32 func_018623C0();
extern s32 func_01863040();
extern s32 func_01863D08();
extern s32 func_01865B08();

void func_01861650(s32 a0, s32 a1) {
    if (((a1 >= 64) && (a1 < 128) && (M(s32, a0, 0xc0) == 2) && (M(s32, a0, 0x74) >= 5))) {
        M(s32, M(s32, a0, 0x11c), 0x110)--;
        func_01860F10(a0, 1);
    }
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_01865B08;
        break;
    case 128:
        M(s32, a0, 0xe8) = func_01861800;
        break;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = func_018623C0;
            break;
        case 1:
            M(s32, a0, 0xe8) = func_01863D08;
            break;
        default:
            M(s32, a0, 0xe8) = func_01863040;
            break;
        }
        break;
    default:
        (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
    }
}
