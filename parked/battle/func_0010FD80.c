/* Parked: score 120. Stops all sounds and unloads the stored bank; two registers and a delay slot differ. */
#include "common.h"
#include "battle.h"

extern void *D_001657F0;

/* Stops every sound handle and unloads the stored bank. */
void func_0010FD80(void) {
    SdBankRequest request;
    s32 i;

    for (i = 0; i < 0x80; i++) {
        mSdStop(i);
    }
    (*(void (**)(void))0x100AB0)();
    if (D_001657F0 != 0) {
        request.unk0 = 0;
        request.bank = 0x1D;
        request.data = D_001657F0;
        request.unkC = 0;
        ((s32 (*)(void *)) *(s32 *)0x102248)(&request);
        (*(void (**)(void))0x102250)();
    }
}
