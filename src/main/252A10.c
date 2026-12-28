#include "common.h"

extern s32 sceMcSync(s32, s32 *, s32 *);

s32 func_00252A10(void) {
    s32 a;
    s32 b;

    return (sceMcSync(0, &a, &b) != 0) ? 0 : -1;
}
