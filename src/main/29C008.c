/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002A50B8(s32);
extern s32 D_00401AD8;

s32 _sbrk_r(s32 *reentError, s32 arg1) {
    s32 result;
    s32 error;
    D_00401AD8 = 0;
    result = func_002A50B8(arg1);
    if (result == 0xFFFFFFFF) {
        error = D_00401AD8;
        if (error != 0) {
            *reentError = error;
        }
    }
    return result;
}
