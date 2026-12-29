/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 _localeconv_r(s32);
extern s32 _impure_ptr;

s32 localeconv(void) {
    return _localeconv_r(_impure_ptr);
}
