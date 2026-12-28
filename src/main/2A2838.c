/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 _setlocale_r(s32, s32, s32);
extern s32 _impure_ptr;

s32 func_002A2838(s32 arg0, s32 arg1) {
    return _setlocale_r(_impure_ptr, arg0, arg1);
}
