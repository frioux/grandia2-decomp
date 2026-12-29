#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern s32 gSavedStream;
extern s32 gSavedStreamSlot;
extern s32 gSavedStreamPosition;
extern s32 SoundPlay(s32, s32);
extern void SoundSetVolume(s32, s32, s32);

s32 SoundSavedStreamTick(void) {
    SoundStatus status;

    if (gSavedStream == 0) {
        return 1;
    }
    mSdGetStatus(gSavedStreamSlot, &status);
    if (status.state == 1) {
        return 0;
    }
    if (status.state == 2) {
        SoundPlay(gSavedStreamSlot, gSavedStream);
        SoundSetVolume(gSavedStreamSlot, gSavedStreamPosition, 0);
        return 1;
    }
}
