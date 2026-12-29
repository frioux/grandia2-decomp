/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceDmaDebugMode;

s32 func_0027C358(s32 value) {
    s32 old = _sceDmaDebugMode;

    _sceDmaDebugMode = value;
    return old;
}
