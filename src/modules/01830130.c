#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_01830208();
extern s32 func_018313C8();
extern s32 func_01832960();

void func_01830130(s32 a0, s32 a1) {
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_01832960;
        break;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 1:
            M(s32, a0, 0xe8) = func_018313C8;
            break;
        default:
            M(s32, a0, 0xe8) = func_01830208;
            break;
        }
        break;
    default:
        (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
    }
}
