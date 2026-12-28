#include "common.h"

extern void func_00288318(void);
extern void sceMpegAddStrCallback();

void func_00278388(void) {
    func_00288318();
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
