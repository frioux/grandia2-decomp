#include "common.h"
#include "battle.h"
#include "slots.h"

extern void func_00144880();
extern s32 func_00144890(s32 *, s32);
extern s32 D_00161884;
extern s32 D_001657F0;
extern s32 D_00166518;
extern s32 D_00166538;

void func_0010FD10(void) {
    if (D_001657F0 == 0) {
        func_00144880();
        if (D_00161884 >= 0) {
            (*(s32 (**)(s32 *))func_00254CD0Slot)(&D_00166518);
            D_001657F0 = func_00144890(&D_00166538, 0);
        }
    }
}


/* Stops every sound handle and unloads the stored bank. */
void func_0010FD80(void) {
    SdBankRequest request;
    s32 i;
    s32 load;
    for (i = 0; i < 0x80; i++) {
        mSdStop(i);
    }
    njWaitVSync();
    if (D_001657F0 != 0) {
        request.unk0 = 0;
        request.bank = 0x1D;
        load = *((s32 *) 0x102248);
        request.data = (void *)D_001657F0;
        request.unkC = 0;
        ((s32 (*)(void *)) load)(&request);
        sdFlush();
    }
}
