#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork titleSndManager;

extern void func_00184410(s32, s32, s32);
extern void func_00183880(s32, s32);

void func_00184488(s32 bank, s32 volume, s32 time) {
    s32 i;
    SoundStatus status;
    Voice *voice;
    s32 count = titleSndManager.voiceCount;

    for (i = 0; i < count; i++) {
        voice = &((Voice *)titleSndManager.voices)[i];
        mSdGetStatus(voice->handle, &status);
        if (status.bank == bank) {
            voice->volume = volume;
            func_00184410(voice->handle, volume, time);
        }
    }
    func_00183880(bank, volume);
}
