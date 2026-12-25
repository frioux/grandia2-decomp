/* Parked, BankLoadAsync. Score ~900: the switch dispatch and the SdBankRequest stores differ. */
#include "common.h"
#include "battle.h"

#pragma nosched

extern s32 D_0016CB3C;
extern s32 D_0016CB40;

s32 BankLoadAsync(s32 bank, void *data) {
    s32 handle;

    switch (D_0016CB40) {
    case 0:
        for (handle = 0x40; handle < 0x60; handle++) {
            mSdStop(handle);
        }
        D_0016CB3C = 0x40;
        D_0016CB40 = bank;
        break;
    case -1:
        if (mSdLoading() == 0) {
            D_0016CB40 = 0;
            return 1;
        }
        break;
    default: {
        SdBankRequest request;

        request.bank = D_0016CB40;
        request.unkC = 0;
        request.unk0 = 0;
        request.data = data;

        mSdLoadBank(&request);
        D_0016CB40 = -1;
    }
    }
    return 0;
}
