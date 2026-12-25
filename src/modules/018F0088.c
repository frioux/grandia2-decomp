#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_018F01B8(s32);
extern s32 func_018F0618();
extern s32 func_018F11D8();
extern s32 func_018F1C60();

void func_018F0088(s32 a0, s32 a1) {
    if (((a1 >= 64) && (a1 < 128) && (M(s32, a0, 0xc0) == 2) && (M(s32, a0, 0x74) >= 5))) {
        func_018F01B8(a0);
    }
    switch (a1) {
    case 128:
        M(s32, a0, 0xe8) = func_018F0618;
        break;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 1:
            M(s32, a0, 0xe8) = func_018F1C60;
            break;
        default:
            M(s32, a0, 0xe8) = func_018F11D8;
            break;
        }
        break;
    default:
        (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
    }
}
