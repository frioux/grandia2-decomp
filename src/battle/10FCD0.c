#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern u8 *PackEntry(s32 *table, s32 i);

void SoundLoadPackBank(s32 *pack) {
    SdBankRequest request;

    request.unk0 = 0;
    request.bank = 700;
    request.data = PackEntry(pack, 10);
    request.unkC = 0;
    mSdLoadBank(&request);
}
