#include "common.h"

extern s32 D_00183190;
extern s32 D_00183194;
extern s32 D_00183198;

void func_0017B230(s32 arg0, s32 arg1) {
    do {

    } while ((*(s32 (**)(s32, s32))0x100038)(arg0, arg1) == 0);
}

void func_0017B278(s32 a, s32 b, s32 c) {
    D_00183190 = a;
    D_00183198 = b;
    D_00183194 = c;
    (*(s32 (**)(s32, s32, s32))0x10003C)(D_00183190, D_00183198, D_00183194);
}
