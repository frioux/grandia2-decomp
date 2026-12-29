/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

s32 _sceSifLoadElfPart(s32, s32, s32 *, s32);
s32 sceSifLoadElfPart(s32, s32, s32);
s32 sceSifLoadElfPart(s32 arg0, s32 arg1, s32 arg2) {
    return _sceSifLoadElfPart(arg0, arg1, arg2, 1);
}
