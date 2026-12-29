#include "common.h"
#include "slots.h"
#include "battle.h"
#include "btl_actor.h"

extern s32 btlHeldSeHandle;
extern s32 btlFrameSeCount;
extern s32 btlFrameSeList[];

/* As SePlay, on the handles 0x40 to 0x5F.
   Each sound starts at most once until the list is cleared. */
s32 SePlayHeld(s32 sound, f32 *position) {
    SdPlayRequest request;
    SdPlayAtRequest at;
    SdVolumeRequest volume;
    s32 i;

    if (btlFrameSeCount >= 16) {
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
    if (position == NULL) {
        request.sound = sound;
        request.handle = btlHeldSeHandle;
        request.unk8 = 0;
        request.unkC = 0;
        request.unk10 = 0;
        if (((s32 (*)(SdPlayRequest *))*(s32 *)sdPlaySlot)(&request) != 0) {
            ((void (*)(s32))*(s32 *)sdStopSlot)(btlHeldSeHandle);
        }
    } else {
        at.sound = sound;
        at.handle = btlHeldSeHandle;
        at.position[0] = position[0];
        at.position[1] = position[1];
        at.position[2] = position[2];
        if (((s32 (*)(SdPlayAtRequest *))*(s32 *)sdPlayAt_3Slot)(&at) != 0) {
            ((void (*)(s32))*(s32 *)sdStopSlot)(btlHeldSeHandle);
        }
    }
    volume.volume = 0xFF;
    volume.time = 0;
    volume.handle = btlHeldSeHandle;
    ((s32 (*)(SdVolumeRequest *))*(s32 *)sdSetVolumeSlot)(&volume);
    return btlHeldSeHandle;
}
