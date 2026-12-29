/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern u32 strlen(s32);
extern s32 memcpy(s32, s32, u32);
extern s32 _sceMcCurDirBuf;

void _sceMcChdirApdx(s32 arg0) {
    s32 temp_s0;
    u32 var_s0;
    if (arg0 != 0) {
        temp_s0 = ((s32) (&_sceMcCurDirBuf)) | 0x20000000;
        if (strlen(temp_s0) < 0x400U) {
            var_s0 = strlen(temp_s0);
        } else {
            var_s0 = 0x3FF;
        }
        memcpy(arg0, ((s32) (&_sceMcCurDirBuf)) | 0x20000000, var_s0);
        *((u8 *) (arg0 + var_s0)) = 0;
    }
}
