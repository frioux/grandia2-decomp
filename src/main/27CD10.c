/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void printf(s32 *);
extern s32 _sceDmaCallbackStr;

s32 sceDmaCallback(void) {
    printf(&_sceDmaCallbackStr);
    return 0;
}
