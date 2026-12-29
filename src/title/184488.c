#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork titleSndManager;

extern void SoundSetVolume(s32, s32, s32);
extern void SoundLimitSet(s32, s32);

void SoundSetBankVolume(s32 bank, s32 volume, s32 time) {
    s32 i;
    SoundStatus status;
    Voice *voice;
    s32 count = titleSndManager.voiceCount;

    for (i = 0; i < count; i++) {
        voice = &((Voice *)titleSndManager.voices)[i];
        mSdGetStatus(voice->handle, &status);
        if (status.bank == bank) {
            voice->volume = volume;
            SoundSetVolume(voice->handle, volume, time);
        }
    }
    SoundLimitSet(bank, volume);
}
