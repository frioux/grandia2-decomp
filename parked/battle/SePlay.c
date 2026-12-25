/* Parked, SePlay. Score ~1400: control flow matches; counter update and position copy
 * scheduling differ. */
#include "common.h"
#include "battle.h"
#pragma nosched

extern s32 D_0016CB38;
extern s32 D_0016CB44;
extern s32 D_0016CB48[];

s32 SePlay(s32 sound, f32 *position) {
    SdPlayRequest request;
    SdPlayAtRequest at;
    SdVolumeRequest volume;
    s32 i;
    s32 (*play)(void *);

    if (D_0016CB44 >= 0x10) {
        return -1;
    }
    for (i = 0; i < D_0016CB44; i++) {
        if (D_0016CB48[i] == sound) {
            return -1;
        }
    }
    D_0016CB48[D_0016CB44++] = sound;
    if (++D_0016CB38 >= 0x40) {
        D_0016CB38 = 0;
    }
    if (position == 0) {
        request.sound = sound;
        request.handle = D_0016CB38;
        request.unk10 = 0;
        request.unk8 = 0;
        request.unkC = 0;
        play = mSdPlay;
        if (play(&request) != 0) {
            mSdStop(D_0016CB38);
        }
    } else {
        at.sound = sound;
        at.handle = D_0016CB38;
        play = mSdPlayAt;
        at.position[0] = position[0];
        at.position[1] = position[1];
        at.position[2] = position[2];
        if (play(&at) != 0) {
            mSdStop(D_0016CB38);
        }
    }
    volume.handle = D_0016CB38;
    volume.volume = 0xFF;
    volume.time = 0;
    mSdSetVolume(&volume);
    return D_0016CB38;
}
