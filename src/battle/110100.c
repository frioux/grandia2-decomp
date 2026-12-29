#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern s32 btlHeldSeHandle;
extern s32 btlFrameSeCount;
extern s32 btlFrameSeList[];

/* SePlayHeld with the other request words. */
s32 SePlayEx(s32 sound, s32 arg1, s32 arg2, s32 arg3) {
    SdPlayRequest request;
    SdVolumeRequest volume;
    s32 i;

    if (btlFrameSeCount >= 0x10) {
        return -1;
    }
    for (i = 0; i < btlFrameSeCount; i++) {
        if (btlFrameSeList[i] == sound) {
            return -1;
        }
    }
    btlFrameSeList[btlFrameSeCount] = sound;
    btlFrameSeCount++;
    btlHeldSeHandle++;
    if (btlHeldSeHandle >= 0x60) {
        btlHeldSeHandle = 0x40;
    }
    request.sound = sound;
    request.handle = btlHeldSeHandle;
    request.unk8 = arg1;
    request.unkC = arg2;
    /* The loop that runs once is what gets the disc's instruction order. */
    do {
        request.unk10 = arg3;
        if (sdPlay(&request) != 0) {
            mSdStop(btlHeldSeHandle);
        }
        volume.volume = 0xFF;
        volume.handle = btlHeldSeHandle;
    } while (0);
    volume.time = 0;
    sdSetVolume(&volume);
    return btlHeldSeHandle;
}
