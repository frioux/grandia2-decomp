#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork titleSndManager;
extern void SoundSetVolume(s32, s32, s32);

s32 SoundStartInSlot(s32 handle, s32 sound) {
    SdStreamRequest request = { handle, sound, 0, 0 };
    s32 error;

    error = mSdPlayStream(&request);
    if (error != 0) {
        return error;
    }
    SoundSetVolume(handle, 0xFF, 0);
    titleSndManager.slots[handle].used = 1;
    titleSndManager.slots[handle].sound = sound;
    return handle;
}
