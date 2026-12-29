/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern void newlibStdInit(void *, s32, s32, void *);
extern s32 _cleanup_r;

void __sinit(void *arg0) {
    void *temp_s1;

    temp_s1 = arg0 + 0x1E4;
    *(s32 **)((u8 *)(arg0) + 0x3C) = &_cleanup_r;
    *(s32 *)((u8 *)(arg0) + 0x38) = 1;
    newlibStdInit(temp_s1, 4, 0, arg0);
    newlibStdInit(arg0 + 0x23C, 9, 1, arg0);
    newlibStdInit(arg0 + 0x294, 0xA, 2, arg0);
    *(void **)((u8 *)(arg0) + 0x1E0) = temp_s1;
    *(s32 *)((u8 *)(arg0) + 0x1DC) = 3;
    *(s32 *)((u8 *)(arg0) + 0x1D8) = 0;
}
