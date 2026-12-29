/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 *__errno();

s32 _sceGlueStubEio1(void) {
    *__errno() = 5;
    return -1;
}
