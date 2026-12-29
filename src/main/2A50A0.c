/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

s32 sysGlueClose(void) {
    return -0x1;
}

s32 _sceGlueStubFail(void) {
    return -0x1;
}

s32 sysGlueLseek(void) {
    return -0x1;
}
