#include "common.h"
extern s32 D_0018EF90;
extern void func_001852A0(s32);
extern void EvtScnrInputUpdate(s32);
extern void func_0017A7E0();

void func_0017A7E0(void) {
    func_001852A0(D_0018EF90);
}

void EvtScnrPadUpdate(s32 arg0) {
    func_0017A7E0();
    EvtScnrInputUpdate(arg0);
}
