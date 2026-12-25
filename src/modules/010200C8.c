#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108164[];
extern s32 func_01020668();
extern s32 func_010232F8();
extern s32 func_01025BB0();
extern s32 func_01026DD0();

void func_010200C8(s32 a0, s32 a1) {
    switch (a1) {
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 67:
            M(s32, a0, 0xe8) = func_01020668;
            break;
        case 68:
            M(s32, a0, 0xe8) = func_010232F8;
            break;
        case 69:
            M(s32, a0, 0xe8) = func_01025BB0;
            break;
        case 70:
            M(s32, a0, 0xe8) = func_01026DD0;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
}
