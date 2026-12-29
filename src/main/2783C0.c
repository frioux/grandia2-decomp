#include "common.h"

extern void viBufDelete(s32);
extern void sceMpegDelete(s32);

s32 videoDecReset(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xA8) = 0;
    return 0;
}

s32 videoDecDelete(s32 arg0) {
    viBufDelete(arg0 + 0x48);
    sceMpegDelete(arg0);
    return 1;
}

s32 videoDecAbort(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xA8) = 1;
    return 0;
}
