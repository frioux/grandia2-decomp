#include "common.h"
extern s32 gCardBuffers;
extern void TitleHeapFree(s32);
extern void CardUnmount(s32);
extern void CardFreeBuffers();

void CardFreeBuffers(void) {
    TitleHeapFree(gCardBuffers);
}

void CardFreeAndUnmount(s32 arg0) {
    CardFreeBuffers();
    CardUnmount(arg0);
}
