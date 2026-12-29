#include "common.h"

extern s32 func_00250750(s32);
typedef struct  {
    s32 a;
    s32 b;
} S;
extern S D_002AF450;
extern s32 D_002AF458;

s32 func_002507F0(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 1) {
        if (arg2 == 0xFFFFFF03) {
            *((s32 *) ((arg0 * 4) + ((u8 *) (&D_002AF450)))) = 8;
        } else {
            *((s32 *) ((arg0 * 4) + ((u8 *) (&D_002AF450)))) = func_00250750(arg0);
        }
        D_002AF458 = 1;
    }
    if (arg1 == 2) {
        D_002AF458 = 1;
        *((s32 *) ((arg0 * 4) + ((u8 *) (&D_002AF450)))) = 0;
    }
    return 0;
}

s32 func_002508A0(void) {
    if ((D_002AF450.a != 8) && (D_002AF450.b != 8)) {
        if ((D_002AF450.a == 0) && (D_002AF450.b == 0)) {
            return 0;
        }
        if (D_002AF450.a == 1) {
            if (D_002AF450.b == 2) {
                return 3;
            }
            goto one;
        }
        if (D_002AF450.b == 2) {
            return 2;
        }
        goto eight;
    one:
        return 1;
    }
eight:
    return 8;
}
