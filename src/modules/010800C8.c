#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108164[];
extern s32 func_010806F0();
extern s32 func_01082958();
extern s32 func_010866F8();
extern s32 func_01088E38();

void func_010800C8(s32 a0, s32 a1) {
    switch (a1) {
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 97:
            M(s32, a0, 0xe8) = func_010806F0;
            break;
        case 98:
            M(s32, a0, 0xe8) = func_01082958;
            break;
        case 99:
            M(s32, a0, 0xe8) = func_010866F8;
            break;
        case 100:
            M(s32, a0, 0xe8) = func_01088E38;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
}
