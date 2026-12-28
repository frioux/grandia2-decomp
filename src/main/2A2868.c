/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002A2828(s32);
extern s32 _impure_ptr;

s32 localeconv(void) {
    return func_002A2828(_impure_ptr);
}
