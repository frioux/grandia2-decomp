/* Parked: score 932. The handle counter and the position copy are scheduled differently. */
#include "common.h"
#include "battle.h"

extern s32 D_0016CB38;
extern s32 D_0016CB44;
extern s32 D_0016CB48[];

s32 SePlay(s32 sound, f32 *position) {
    SdPlayRequest request;
    SdPlayAtRequest at;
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
    D_0016CB38++;
    if (D_0016CB38 >= 0x40) {
        D_0016CB38 = 0;
    }
    do {
        if (position == NULL) {
            request.sound = sound;
            request.handle = D_0016CB38;
            request.unk10 = 0;
            request.unk8 = 0;
            request.unkC = 0;
            if (mSdPlay(&request) != 0) {
                mSdStop(D_0016CB38);
            }
        } else {
            at.sound = sound;
            at.handle = D_0016CB38;
            at.position[0] = position[0];
            at.position[1] = position[1];
            at.position[2] = position[2];
            if (mSdPlayAt(&at) != 0) {
                mSdStop(D_0016CB38);
            }
        }
        volume.volume = 0xFF;
        volume.handle = D_0016CB38;
    } while (0);
    volume.time = 0;
    mSdSetVolume(&volume);
    return D_0016CB38;
}
