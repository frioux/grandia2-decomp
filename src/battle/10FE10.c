#include "common.h"
#include "slots.h"
#include "battle.h"

extern s32 D_0016CB38;
extern s32 btlFrameSeCount;
extern s32 btlFrameSeList[];

/* Plays a sound effect on the next of the handles 0 to 0x3F, at a place if given.
   Each sound starts at most once until the list is cleared. */
s32 SePlay(s32 sound, f32 *position) {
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
    D_0016CB38++;
    if (D_0016CB38 >= 0x40) {
        D_0016CB38 = 0;
    }
    if (position == NULL) {
        request.sound = sound;
        request.handle = D_0016CB38;
        request.unk8 = 0;
        request.unkC = 0;
        request.unk10 = 0;
        if (((s32 (*)(SdPlayRequest *))*(s32 *)sdPlaySlot)(&request) != 0) {
            ((void (*)(s32))*(s32 *)sdStopSlot)(D_0016CB38);
        }
    } else {
        at.sound = sound;
        at.handle = D_0016CB38;
        at.position[0] = position[0];
        at.position[1] = position[1];
        at.position[2] = position[2];
        if (((s32 (*)(SdPlayAtRequest *))*(s32 *)sdPlayAt_3Slot)(&at) != 0) {
            ((void (*)(s32))*(s32 *)sdStopSlot)(D_0016CB38);
        }
    }
    volume.volume = 0xFF;
    volume.time = 0;
    volume.handle = D_0016CB38;
    ((s32 (*)(SdVolumeRequest *))*(s32 *)sdSetVolumeSlot)(&volume);
    return D_0016CB38;
}
