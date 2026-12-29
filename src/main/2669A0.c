#include "common.h"

extern u8 *thPolyPoolPtr;
extern u8 D_00B72400_end[] __asm__("thPolyPoolPtr");
extern s32 thPolyPoolOverflow;
extern char D_003FDAF0[];
extern void scePrintf(const char *, s32, s32);

void *__th_get_poly3dpool_buffer(s32 n) {
    u8 *p = thPolyPoolPtr;

    thPolyPoolPtr = p + n * 16;
    if ((s32)thPolyPoolPtr >= (s32)D_00B72400_end) {
        thPolyPoolOverflow += n;
        scePrintf(D_003FDAF0, 0x3A98, thPolyPoolOverflow);
    }
    return p;
}
