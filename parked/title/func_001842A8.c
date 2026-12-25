#include "common.h"

extern s32 D_0018F0FC;
extern s32 D_0018F100;
extern s32 D_0018F104;
extern s32 func_00184190(s32 x);
extern s32 func_00184410(s32 handle, s32 arg, s32 c);

s32 func_001842A8(void) {
    if (D_0018F0FC != 0) {
        D_0018F100 = func_00184190(D_0018F0FC);
        return func_00184410(D_0018F100, D_0018F104, 0);
    }
    return 0;
}
