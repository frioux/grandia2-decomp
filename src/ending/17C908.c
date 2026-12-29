#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork D_0017FBC0;

extern void func_0017C898(s32, s32, s32);
extern void func_0017BD30(s32, s32);

void func_0017C908(s32 bank, s32 volume, s32 time) {
    s32 i;
    SoundStatus status;
    Voice *voice;
    s32 count = D_0017FBC0.voiceCount;

    for (i = 0; i < count; i++) {
        voice = &D_0017FBC0.voices[i];
        mSdGetStatus(voice->handle, &status);
        if (status.bank == bank) {
            voice->volume = volume;
            func_0017C898(voice->handle, volume, time);
        }
    }
    func_0017BD30(bank, volume);
}
