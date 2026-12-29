/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 sbrk(s32);
extern s32 errno;

s32 _sbrk_r(s32 *reentError, s32 arg1) {
    s32 result;
    s32 error;
    errno = 0;
    result = sbrk(arg1);
    if (result == 0xFFFFFFFF) {
        error = errno;
        if (error != 0) {
            *reentError = error;
        }
    }
    return result;
}
