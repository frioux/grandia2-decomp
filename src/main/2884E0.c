/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern void *_sceMpegCurMp;

void func_002884E0(s32 arg0) {
    *(s32 *)((u8 *)(*(void **)((u8 *)(_sceMpegCurMp) + 0x40)) + 0xD8) = arg0;
}

s32 func_002884F8(void *arg0) {
    return *(s32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0xCC);
}

s32 func_00288508(void *arg0) {
    return *(s32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0xD0);
}

s32 func_00288518(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x40) + 0xB4;
}

s32 func_00288528(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x40) + 0xB4;
}

s32 func_00288538(void *arg0, s32 arg1) {
    s32 temp_v0;
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)(arg0) + 0x40);
    temp_v0 = *(s32 *)((u8 *)(temp_v1) + 0xE8);
    *(s32 *)((u8 *)(temp_v1) + 0xE8) = arg1;
    return temp_v0;
}
