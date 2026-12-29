#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

extern void BtlFileReadBeginStub();
extern s32 BtlFileLoad(s32 *, s32);
extern s32 btlAbortStatus;
extern s32 btlExitBank;
extern s32 btlExitBankDirName;
extern s32 btlExitBankFileName;

void SoundShutdownPrepare(void) {
    if (btlExitBank == 0) {
        BtlFileReadBeginStub();
        if (btlAbortStatus >= 0) {
            (*(s32 (**)(s32 *))gdFsChangeDirSlot)(&btlExitBankDirName);
            btlExitBank = BtlFileLoad(&btlExitBankFileName, 0);
        }
    }
}

/* Stops every sound handle and unloads the stored bank. */
void SoundStopAll(void) {
    SdBankRequest request;
    s32 i;
    s32 load;
    for (i = 0; i < 0x80; i++) {
        mSdStop(i);
    }
    njWaitVSync();
    if (btlExitBank != 0) {
        request.unk0 = 0;
        request.bank = 0x1D;
        load = *((s32 *) 0x102248);
        request.data = (void *)btlExitBank;
        request.unkC = 0;
        ((s32 (*)(void *)) load)(&request);
        sdFlush();
    }
}
