/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002AB880(s32 *, s32 *, s32);
extern s32 _sceLibkernelVersionNo;
extern s32 *D_003FA758;
extern s32 _sceSifLoadIopVersion;
extern void memset(s32 *, s32, s32);
extern s32 _sceSifLoadBindState;

s32 _sceSifLoadFileVersionMismatch(void) {
    s32 var_s0;

    var_s0 = 0;
    if (func_002AB880(&_sceSifLoadIopVersion, &_sceLibkernelVersionNo, 4) != 0) {
        var_s0 = func_002AB880(&_sceSifLoadIopVersion, D_003FA758, 4) != 0;
    }
    return var_s0;
}

s32 sceSifLoadFileReset(void) {
    _sceSifLoadBindState = -1;
    memset(&_sceSifLoadIopVersion, 0, 4);
    return 0;
}
