/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern u8 _lconv[];

u8 *_localeconv_r(void) {
    return _lconv;
}
