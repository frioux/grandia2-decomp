#include "common.h"
extern s32 gCardBuffers;
extern void func_001852A0(s32);
extern void EvtScnrInputUpdate(s32);
extern void CardFreeBuffers();

void CardFreeBuffers(void) {
    func_001852A0(gCardBuffers);
}

void CardFreeAndUnmount(s32 arg0) {
    CardFreeBuffers();
    EvtScnrInputUpdate(arg0);
}
