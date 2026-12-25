#include "common.h"

extern s32 func_00250750(s32);
extern s32 D_002AF450;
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
