/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002A50A0(s32);
extern s32 errno;

s32 _close_r(s32 *reentError, s32 arg1) {
    s32 result;
    s32 error;
    errno = 0;
    result = func_002A50A0(arg1);
    if (result == (-1)) {
        error = errno;
        if (error != 0) {
            *reentError = error;
        }
    }
    return result;
}
