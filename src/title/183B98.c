#include "common.h"

extern u8 titleSndManager[];
extern void TitleHeapFree(s32);

void SoundManagerFree(void) {
    u8 *p = titleSndManager;

    TitleHeapFree(*(s32 *)(p + 4));
    TitleHeapFree(*(s32 *)(p + 0xC));
}
