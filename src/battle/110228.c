#include "common.h"
#include "slots.h"
#include "battle.h"
#include "btl_actor.h"

extern s32 btlHeldSeHandle;
extern s32 btlBankLoadState;

/* Loads a sample bank from data in steps, one a call; 1 when it is loaded. */
s32 BankLoadAsync(s32 bank, void *data) {
    SdBankRequest request;
    s32 handle;

    if (btlBankLoadState == 0) {
        for (handle = 0x40; handle < 0x60; handle++) {
((s32 (*)(s32))*(s32 *)sdStopSlot)(handle);
        }
        btlHeldSeHandle = 0x40;
        btlBankLoadState = bank;
        return 0;
    } else if (btlBankLoadState == -1) {
        if (((s32 (*)(void))*(s32 *)sdLoading_2Slot)() == 0) {
            btlBankLoadState = 0;
            return 1;
        }
    } else {
        request.unk0 = 0;
        request.bank = bank;
        request.data = data;
        request.unkC = 0;
((s32 (*)(void *))*(s32 *)sdLoadBankSlot)(&request);
        btlBankLoadState = -1;
    }
    return 0;
}
