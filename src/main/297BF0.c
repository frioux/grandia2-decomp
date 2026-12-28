/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 *_sceMcGetInfoType;
extern s32 *_sceMcGetInfoFree;
extern s32 *_sceMcGetInfoFormat;

void _sceMcGetInfoApdx(s32 arg0) {
    s32 *temp_a1;
    s32 *temp_v1;
    s32 *temp_v1_2;
    s32 temp_a0;
    temp_a1 = _sceMcGetInfoType;
    temp_a0 = arg0 | 0x20000000;
    if (temp_a1 != 0) {
        *temp_a1 = *((s32 *) (((u8 *) temp_a0) + 0));
    }
    temp_v1 = _sceMcGetInfoFree;
    if (temp_v1 != 0) {
        *temp_v1 = *((s32 *) (((u8 *) temp_a0) + 4));
    }
    temp_v1_2 = _sceMcGetInfoFormat;
    if (temp_v1_2 != 0) {
        *temp_v1_2 = *((s32 *) (((u8 *) temp_a0) + 0x90));
    }
}
