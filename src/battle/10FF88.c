#include "common.h"
#include "slots.h"
#include "battle.h"

extern s32 D_0016CB3C;
extern s32 D_0016CB44;
extern s32 D_0016CB48[];

/* As SePlay, on the handles 0x40 to 0x5F.
   Each sound starts at most once until the list is cleared. */
s32 SePlayHeld(s32 sound, f32 *position) {
    SdPlayRequest request;
    SdPlayAtRequest at;
    SdVolumeRequest volume;
    s32 i;

    if (D_0016CB44 >= 16) {
        return -1;
    }
    for (i = 0; i < D_0016CB44; i++) {
        if (D_0016CB48[i] == sound) {
            return -1;
        }
    }
    D_0016CB48[D_0016CB44] = sound;
    D_0016CB44++;
    D_0016CB3C++;
    if (D_0016CB3C >= 0x60) {
        D_0016CB3C = 0x40;
    }
    if (position == NULL) {
        request.sound = sound;
        request.handle = D_0016CB3C;
        request.unk8 = 0;
        request.unkC = 0;
        request.unk10 = 0;
        if (((s32 (*)(SdPlayRequest *))*(s32 *)sdPlaySlot)(&request) != 0) {
            ((void (*)(s32))*(s32 *)sdStopSlot)(D_0016CB3C);
        }
    } else {
        at.sound = sound;
        at.handle = D_0016CB3C;
        at.position[0] = position[0];
        at.position[1] = position[1];
        at.position[2] = position[2];
        if (((s32 (*)(SdPlayAtRequest *))*(s32 *)sdPlayAt_3Slot)(&at) != 0) {
            ((void (*)(s32))*(s32 *)sdStopSlot)(D_0016CB3C);
        }
    }
    volume.volume = 0xFF;
    volume.time = 0;
    volume.handle = D_0016CB3C;
    ((s32 (*)(SdVolumeRequest *))*(s32 *)sdSetVolumeSlot)(&volume);
    return D_0016CB3C;
}
