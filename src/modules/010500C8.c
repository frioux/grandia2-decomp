#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108164[];
extern s32 func_010506F0();
extern s32 func_01052B20();
extern s32 func_01054F60();
extern s32 func_010567F0();

void func_010500C8(s32 a0, s32 a1) {
    switch (a1) {
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 79:
            M(s32, a0, 0xe8) = func_010506F0;
            break;
        case 80:
            M(s32, a0, 0xe8) = func_01052B20;
            break;
        case 81:
            M(s32, a0, 0xe8) = func_01054F60;
            break;
        case 82:
            M(s32, a0, 0xe8) = func_010567F0;
            break;
        default:
            (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
}
