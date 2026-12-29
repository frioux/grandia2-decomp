/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 sceTtyRead(s32, s32);
extern s32 sceTtyInit();
extern s32 _sceTtyInitDone;

s32 func_002A5000(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 == 0) {
        if (_sceTtyInitDone == 0) {
            if (sceTtyInit() != 0) {
                _sceTtyInitDone = 1;
                goto block_4;
            }
            goto block_5;
        }
        block_4:
        return sceTtyRead(arg1, arg2);
    }
    block_5:
    return -1;
}
