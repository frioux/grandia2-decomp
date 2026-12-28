#include "common.h"
#include "field_msg.h"
#include "battle.h"

extern SndManager D_00237238;

extern void func_0019DE20(s32, s32, s32);
extern void func_0019C4C8(s32, s32);

void func_0019DE98(s32 bank, s32 volume, s32 time) {
    s32 i;
    SndStatus status;
    SndEmitter *voice;
    s32 count = D_00237238.emitterCount;

    for (i = 0; i < count; i++) {
        voice = &D_00237238.emitters[i];
        mSdGetStatus(voice->handle, &status);
        if (status.bank == bank) {
            voice->volume = volume;
            func_0019DE20(voice->handle, volume, time);
        }
    }
    func_0019C4C8(bank, volume);
}
