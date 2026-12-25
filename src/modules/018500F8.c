#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_01850260();
extern s32 func_01851078();
extern s32 func_01851C58();
extern s32 func_01852958();
extern s32 func_01855638();
extern s32 func_01857D70();

void func_018500F8(s32 a0, s32 a1) {
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_01857D70;
        return;
    case 68:
        M(s32, a0, 0xe8) = func_01851078;
        return;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = func_01850260;
            break;
        case 1:
            M(s32, a0, 0xe8) = func_01852958;
            break;
        case 2:
            M(s32, a0, 0xe8) = func_01855638;
            break;
        default:
            M(s32, a0, 0xe8) = func_01851C58;
            break;
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
}
