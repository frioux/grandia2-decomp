#include "common.h"

extern void sceMpegSetDecodeMode(void);
extern void sceMpegAddStrCallback();

void videoDecSetDecodeMode(void) {
    sceMpegSetDecodeMode();
}

s32 videoDecSetStream(void) {
    sceMpegAddStrCallback();
    return 1;
}

extern void viBufBeginPut(void *);
void videoDecBeginPut(u8 *p) {
    viBufBeginPut(p + 0x48);
}

extern void viBufEndPut(void *);
void videoDecEndPut(u8 *p) {
    viBufEndPut(p + 0x48);
}
