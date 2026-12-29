/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void printf(s32 *);
extern s32 _sceDmaSyncNStr;

s32 sceDmaSyncN(void) {
    printf(&_sceDmaSyncNStr);
    return 0;
}
