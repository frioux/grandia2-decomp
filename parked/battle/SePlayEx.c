/* Parked: score 625. SePlay with other request words; the handle and stores are scheduled differently. */
#include "common.h"
#include "battle.h"

extern s32 D_0016CB3C;
extern s32 D_0016CB44;
extern s32 D_0016CB48[];

s32 SePlayEx(s32 sound, s32 arg1, s32 arg2, s32 arg3) {
    SdPlayRequest request;
    SdVolumeRequest volume;
    s32 i;

    if (D_0016CB44 >= 0x10) {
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
    request.sound = sound;
    request.handle = D_0016CB3C;
    request.unk8 = arg1;
    request.unkC = arg2;
    request.unk10 = arg3;
    if (mSdPlay((void *)&request) != 0) {
        mSdStop(D_0016CB3C);
    }
    volume.volume = 0xFF;
    volume.handle = D_0016CB3C;
    volume.time = 0;
    mSdSetVolume(&volume);
    return D_0016CB3C;
}
