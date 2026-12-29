#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork D_0017FBC0;
extern void func_0017C898(s32, s32, s32);

s32 func_0017C5B0(s32 handle, s32 sound) {
    SdStreamRequest request = { handle, sound, 0, 0 };
    s32 error;

    error = mSdPlayStream(&request);
    if (error != 0) {
        return error;
    }
    func_0017C898(handle, 0xFF, 0);
    D_0017FBC0.slots[handle].used = 1;
    D_0017FBC0.slots[handle].sound = sound;
    return handle;
}
