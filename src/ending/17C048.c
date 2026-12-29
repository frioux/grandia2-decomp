#include "common.h"

extern u8 endingSndManager[];
extern void EndingHeapFree(s32);

void SoundManagerFree(void) {
    u8 *p = endingSndManager;

    EndingHeapFree(*(s32 *)(p + 4));
    EndingHeapFree(*(s32 *)(p + 0xC));
}
