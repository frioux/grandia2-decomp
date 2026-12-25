#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_011B0270();
extern s32 func_011B0E78();
extern s32 func_011B12A8();
extern s32 func_011B1E90();
extern s32 func_011B39D0();

void func_011B00D8(s32 a0, s32 a1) {
    switch (a1) {
    case 128:
        M(s32, a0, 0xe8) = func_011B0270;
        break;
    case 65:
        M(s32, a0, 0xe8) = func_011B0E78;
        break;
    case 66:
        M(s32, a0, 0xe8) = func_011B0E78;
        break;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = func_011B12A8;
            break;
        case 1:
            M(s32, a0, 0xe8) = func_011B1E90;
            break;
        case 2:
            M(s32, a0, 0xe8) = func_011B39D0;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
            break;
        }
        break;
    default:
        (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
    }
}
