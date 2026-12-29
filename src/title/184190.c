#include "common.h"
#include "battle.h"
#include "sound_slots.h"
#include "slots.h"

extern SoundWork titleSndManager;

extern s32 SoundStartInSlot(s32, s32);
extern s32 SoundAllocSlot(void);
extern s32 gSavedStream;
extern s32 gSavedStreamSlot;
extern s32 gSavedStreamPosition;
extern void SoundSetVolume(s32 handle, s32 arg, s32 c);
extern void SoundPlay(s32 handle, s32 x);

s32 SoundPlayOnce(s32 sound) {
    s32 i;
    SoundSlot *slot;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        slot = &titleSndManager.slots[i];
        if (slot->used != 0 && slot->sound == sound) {
            /* matching quirk */
            do {
                if (slot->flags & 1) {
                    if (mSdGetStatus(i, &status) != -3) {
                        return i;
                    }
                    SoundStartInSlot(i, sound);
                    return i;
                }
                mSdGetStatus(i, &status);
                if (status.kind == 4) {
                    return i;
                }
            } while (0);
        }
    }
    SoundStartInSlot(SoundAllocSlot(), sound);
}

s32 SoundRestartSaved(void) {
    if (gSavedStream != 0) {
        gSavedStreamSlot = SoundPlayOnce(gSavedStream);
        SoundSetVolume(gSavedStreamSlot, gSavedStreamPosition, 0);
    } else {
        return 0;
    }
}

typedef struct {
    s8 state;
    u8 unk1[2];
    u8 busy;
    u8 unk4[0xC];
} StreamStatus;

s32 SoundSavedStreamTick(void) {
    StreamStatus status;

    if (gSavedStream == 0) {
        return 1;
    }
    (*(s32 (**)(s32, StreamStatus *))sdGetStatusSlot)(gSavedStreamSlot, &status);
    if (status.busy != 0) {
        sdStop(gSavedStreamSlot);
        SoundRestartSaved();
        return 0;
    }
    if (status.state == 1) {
        return 0;
    } else if (status.state == 2) {
        SoundPlay(gSavedStreamSlot, gSavedStream);
        return 1;
    }
}
