#include "common.h"

extern s32 D_00183190;
extern s32 D_00183194;
extern s32 D_00183198;
extern s32 func_001793F8(void);
extern void func_00178CC0(void);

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

s32 func_0017B2C0(s32 a) {
    s32 mode = (*(s32 (**)(void))0x100028)();

    if (func_001793F8() == 1) {
        func_00178CC0();
    }
    if (mode == 1 || mode == 4) {
        (*(s32 (**)(s32, s32, s32))0x10003C)(a, D_00183198, D_00183194);
        return 2;
    }
    return mode;
}

s32 func_0017B350(s32 a, s32 b, s32 c) {
    s32 result;

    while ((*(s32 (**)(void))0x10036C)() != 0) {
        if (func_001793F8() == 1) {
            func_00178CC0();
        }
    }
    result = (*(s32 (**)(s32, s32, s32))0x10038C)(a, b, c);
    if (result != 0) {
        if (func_001793F8() == 1) {
            func_00178CC0();
        }
        return result;
    }
    return 0;
}
