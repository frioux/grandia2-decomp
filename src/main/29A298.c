#include "common.h"

extern s32 _impure_ptr;

s32 __errno(void) {
    return _impure_ptr;
}
