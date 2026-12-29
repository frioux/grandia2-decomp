/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern void *_sceMpegCurMp;

void _sceMpegSetImageAddr(s32 arg0) {
    *(s32 *)((u8 *)(*(void **)((u8 *)(_sceMpegCurMp) + 0x40)) + 0xD8) = arg0;
}

s32 sceMpegDispWidth(void *arg0) {
    return *(s32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0xCC);
}

s32 sceMpegDispHeight(void *arg0) {
    return *(s32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0xD0);
}

s32 sceMpegDispCenterOffX(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x40) + 0xB4;
}

s32 sceMpegDispCenterOffY(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x40) + 0xB4;
}

s32 _sceMpegSetBrokenLink(void *arg0, s32 arg1) {
    s32 temp_v0;
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)(arg0) + 0x40);
    temp_v0 = *(s32 *)((u8 *)(temp_v1) + 0xE8);
    *(s32 *)((u8 *)(temp_v1) + 0xE8) = arg1;
    return temp_v0;
}
