#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108164[];
extern s32 func_01000500();
extern s32 func_01001B90();
extern s32 func_01006BA0();
extern s32 func_0100B918();

void func_010000C8(s32 a0, s32 a1) {
    switch (a1) {
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 61:
            M(s32, a0, 0xe8) = func_01000500;
            break;
        case 62:
            M(s32, a0, 0xe8) = func_01001B90;
            break;
        case 63:
            M(s32, a0, 0xe8) = func_01006BA0;
            break;
        case 64:
            M(s32, a0, 0xe8) = func_0100B918;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
}
