#include "common.h"
#include "battle.h"
#include "snd_manager.h"

extern SoundWork titleSndManager;
extern void func_00184410(s32, s32, s32);

s32 func_00184100(s32 handle, s32 sound) {
    SdStreamRequest request = { handle, sound, 0, 0 };
    s32 error;

    error = mSdPlayStream(&request);
    if (error != 0) {
        return error;
    }
    func_00184410(handle, 0xFF, 0);
    titleSndManager.slots[handle].used = 1;
    titleSndManager.slots[handle].sound = sound;
    return handle;
}
