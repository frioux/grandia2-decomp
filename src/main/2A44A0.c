/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002A50A0(s32);
extern s32 D_00401AD8;

s32 func_002A44A0(s32 *reentError, s32 arg1) {
    s32 result;
    s32 error;
    D_00401AD8 = 0;
    result = func_002A50A0(arg1);
    if (result == (-1)) {
        error = D_00401AD8;
        if (error != 0) {
            *reentError = error;
        }
    }
    return result;
}
