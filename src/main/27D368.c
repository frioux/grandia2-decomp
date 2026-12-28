/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void InvalidDCache(void *, s32);
extern s32 _scePadPortTable;

void *_scePadGetDmaStr(s32 arg0, s32 arg1) {
    void *temp_s0;
    s16 past; /* 0x80 when the first is behind the second */
    temp_s0 = *((s32 *) (((arg0 * 0x70) + (arg1 * 0x1C)) + ((u8 *) (&_scePadPortTable))));
    InvalidDCache(temp_s0, temp_s0 + 0x100);
    past = ((*((s32 *) (((u8 *) temp_s0) + 0x58))) < (*((s32 *) (((u8 *) temp_s0) + 0xD8)))) << 7;
    return temp_s0 + past;
}
