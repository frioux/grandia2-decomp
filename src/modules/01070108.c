#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108164[];
extern s32 func_01070260();
extern s32 func_01071FA8();
extern s32 func_01073E08();
extern s32 func_01075E30();
extern s32 func_01077F78();

void func_01070108(s32 a0, s32 a1) {
    switch (a1) {
    case 160:
        M(s32, a0, 0xe8) = func_01070260;
        return;
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 91:
            M(s32, a0, 0xe8) = func_01071FA8;
            break;
        case 92:
            M(s32, a0, 0xe8) = func_01073E08;
            break;
        case 93:
            M(s32, a0, 0xe8) = func_01075E30;
            break;
        case 94:
            M(s32, a0, 0xe8) = func_01077F78;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
}
