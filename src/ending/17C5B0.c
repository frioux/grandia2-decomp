#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork endingSndManager;
extern void SoundSetVolume(s32, s32, s32);

s32 SoundStartInSlot(s32 handle, s32 sound) {
    SdStreamRequest request = { handle, sound, 0, 0 };
    s32 error;

    error = mSdPlayStream(&request);
    if (error != 0) {
        return error;
    }
    SoundSetVolume(handle, 0xFF, 0);
    endingSndManager.slots[handle].used = 1;
    endingSndManager.slots[handle].sound = sound;
    return handle;
}
