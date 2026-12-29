/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002A4F80(s32, s32, s32);
extern s32 errno;

s32 _write_r(s32 *reentError, s32 arg1, s32 arg2, s32 arg3) {
    s32 result;
    s32 error;
    errno = 0;
    result = func_002A4F80(arg1, arg2, arg3);
    if (result == (-1)) {
        error = errno;
        if (error != 0) {
            *reentError = error;
        }
    }
    return result;
}
