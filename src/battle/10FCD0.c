#include "common.h"
#include "battle.h"

extern u8 *func_0010F9C0(s32 *table, s32 i);

void func_0010FCD0(s32 *pack) {
    SdBankRequest request;

    request.unk0 = 0;
    request.bank = 700;
    request.data = func_0010F9C0(pack, 10);
    request.unkC = 0;
    mSdLoadBank(&request);
}
