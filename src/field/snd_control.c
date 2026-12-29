/*
 * Stopping, saving, looping and fading sounds.
 */
#include "common.h"
#include "field_msg.h"
#include "battle.h"
#include "slots.h"
#include "sd.h"

extern SndManager gSndManager;
extern s32 gSndAmbientNumber;
extern s32 gSndAmbientHandle;
extern s32 gSndAmbientVolume;

extern void SndLimitSet(s32, s32);

extern s32 SndGetStreamSound();

void SndSetBankVolume(s32 bank, s32 volume, s32 time) {
    s32 i;
    SndStatus status;
    SndEmitter *voice;
    s32 count = gSndManager.emitterCount;

    for (i = 0; i < count; i++) {
        voice = &gSndManager.emitters[i];
        mSdGetStatus(voice->handle, &status);
        if (status.bank == bank) {
            voice->volume = volume;
            SndSetVolume(voice->handle, volume, time);
        }
    }
    SndLimitSet(bank, volume);
}

void SndFree(s32 handle) {
    SndSlot *slot;
    SndSlot *entry;

    if (handle >= 0 && handle < gSndManager.slotCount) {
        slot = &gSndManager.slots[handle];
        if (slot->used != 0) {
            slot->used = 0;
            entry = (SndSlot *)(handle * 8 + (s32)gSndManager.slots);
            entry->flags = 0;
            entry->sound = 0;
            mSdStop(handle);
        }
    }
}

void SndStopAll(void) {
    SndSlot *slot;
    s32 i;
    SndStatus status;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                mSdStop(i);
            }
        }
        gSndManager.slots[i].used = 0;
        slot = (SndSlot *)(i * 8 + (s32)gSndManager.slots);
        slot->flags = 0;
        slot->sound = 0;
    }
}

void SndSaveAmbient(void) {
    s32 i;
    s32 found = 0;
    SndStatus status;
    SndSlot *slot;

    for (i = 0; i < gSndManager.slotCount; i++) {
        slot = &gSndManager.slots[i];
        if (slot->used != 0) {
            mSdGetStatus(i, &status);
            if (status.state > 0) {
                if (status.type == 4) {
                    if (status.bank == 0xE && found == 0) {
                        found = 1;
                        gSndAmbientHandle = i;
                        gSndAmbientNumber = slot->sound;
                        gSndAmbientVolume = (status.volume >> 8) - 1;
                    }
                } else if (!(gSndManager.slots[i].flags & 1)) {
                    slot->used = 0;
                    slot->sound = 0;
                }
                mSdStop(i);
            }
        }
    }
    if (found == 0) {
        gSndAmbientNumber = 0;
    }
}

void SndStopDriver(void) {
    s32 i;
    SndStatus status;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SndStatus *))sdGetStatusSlot)(i, &status) != -3) {
                (*(s32 (**)(s32))sdStopSlot)(i);
            }
        }
    }
}

/* Releases every channel but those of attribute 0xE still playing. */
void SndReleaseAll(void) {
    SdStatus status;
    s32 i;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if ((s8)status.attr == 0xE) {
                    continue;
                }
                sdStop(i);
            }
        } else {
            sdGetStatus(i, &status);
        }
        gSndManager.slots[i].used = 0;
        gSndManager.slots[i].flags = gSndManager.slots[i].sound = 0;
    }
}

s32 SndGetStreamSound(void) {
    s32 i;
    SndStatus status;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SndStatus *))sdGetStatusSlot)(i, &status) != -3 && status.type == 4) {
                return gSndManager.slots[i].sound;
            }
        }
    }
}

s32 SndGetStreamHandle(void) {
    s32 i;
    SndStatus status;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SndStatus *))sdGetStatusSlot)(i, &status) != -3 && status.type == 4) {
                return i;
            }
        }
    }
    return -1;
}

/* Starts or stops the looping sound of `sound`. */
s32 SndSetLoop(s32 sound, s32 on) {
    SdStatus status;
    s32 i;

    if (sound != 0) {
        for (i = 0; i < gSndManager.emitterCount; i++) {
            SndEmitter *e = &gSndManager.emitters[i];

            if (e->id == sound) {
                if (on != 0) {
                    if (e->flags & 1) {
                        return 1;
                    }
                    e->state = 0;
                    e->flags |= 1;
                } else {
                    e->state = 0;
                    {
                        s32 mask = ~1;
                        e->flags &= mask;
                    }
                    if (e->handle < 0) {
                        return 0;
                    }
                    sdGetStatus(e->handle, &status);
                    if (status.state > 0) {
                        sdStop(e->handle);
                    }
                }
                return 1;
            }
        }
        return 0;
    }
}

void SndFadeOutSlots(void) {
    s32 i;
    SndStatus status;
    SndSlot *slot;

    for (i = 0; i < 0x40; i++) {
        slot = &gSndManager.slots[i];
        if (slot->used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                switch (status.type) {
                case 4:
                    if (status.bank != 0xE) {
                        SndSetVolume(i, 0, 0x30);
                    }
                    break;
                case 5:
                    if (slot->used != 0) {
                        SndSetVolume(i, 0, 0x30);
                    }
                    break;
                }
            }
        }
    }
}

/* Stops the sounds of the map and remembers the background sound. */
void SndSaveAmbientAndStop(void) {
    SdStatus status;
    s32 found = 0;
    s32 i;

    for (i = 0; i < gSndManager.slotCount; i++) {
        SndSlot *slot = &gSndManager.slots[i];

        if (slot->used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if ((s8)status.type == 4) {
                    if ((s8)status.attr == 0xE && found == 0) {
                        gSndAmbientHandle = i;
                        found = 1;
                        gSndAmbientNumber = slot->sound;
                        gSndAmbientVolume = (status.volume >> 8) - 1;
                    }
                } else {
                    if (!(gSndManager.slots[i].flags & 1)) {
                        slot->used = 0;
                        slot->sound = 0;
                    }
                    sdStop(i);
                }
            }
        }
    }
    if (found == 0) {
        gSndAmbientNumber = 0;
    }
}

void SndFadeStream(void) {
    SndSetVolume(SndGetStreamSound(), 0, 0xA);
}
