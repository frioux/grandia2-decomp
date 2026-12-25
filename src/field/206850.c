#include "common.h"

extern s32 D_002396D0;
extern s32 D_002396D4;
extern s8 D_2473F0;

s32 func_00206850(void) {
    return D_002396D0;
}

s32 func_00206860(void) {
    return D_002396D4;
}

s8 func_00206870(s32 arg0) {
    return *(arg0 + (&D_2473F0));
}
