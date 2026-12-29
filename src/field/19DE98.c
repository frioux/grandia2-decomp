#include "common.h"
#include "field_msg.h"
#include "battle.h"

extern SndManager gSndManager;

extern void SndLimitSet(s32, s32);

void SndSetBankVolume(s32 bank, s32 volume, s32 time) {
    s32 i;
    SndStatus status;
    SndEmitter *voice;
    s32 count = gSndManager.emitterCount;

    for (i = 0; i < count; i++) {
        voice = &gSndManager.emitters[i];
        mSdGetStatus(voice->handle, &status);
        if (status.bank == bank) {
            voice->volume = volume;
            SndSetVolume(voice->handle, volume, time);
        }
    }
    SndLimitSet(bank, volume);
}
