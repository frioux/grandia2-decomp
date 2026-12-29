#include "common.h"
#include "battle.h"

typedef struct {
    s8 state;
    u8 unk1;
    s8 bank;
    u8 unk3;
    s32 unk4;
} SoundStatus;

extern s32 func_0017BE08(s32);

void func_0017C898(s32 handle, s32 volume, s32 time) {
    SdVolumeRequest request = { handle, volume, time };
    SoundStatus status;
    s32 limit;
    s32 level;

    /* matching quirk: the volume asked for is read through its address,
       and the parameter is touched */
    level = *&volume;
    volume++;
    volume--;
    mSdGetStatus(handle, &status);
    limit = func_0017BE08(status.bank);
    if (limit >= 0 && limit < level) {
        request.volume = limit;
    }
    mSdSetVolume(&request);
}
