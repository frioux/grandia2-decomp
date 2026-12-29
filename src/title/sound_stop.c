/* The rest of the sound manager (sound.c): stopping, fading and looping. */
#include "common.h"
#include "slots.h"
#include "snd_manager.h"
#include "sd_client.h"
#include "gdfs.h"

#define SND_SLOTS 64
#define AMBIENT_BANK 0xE /* streams of this bank are the background sound */

#define SD_TYPE_STREAM 4
#define SD_TYPE_SAMPLE 5

/* sdGetStatus's answer for a handle the driver does not have */
#define SD_NO_HANDLE -3

extern SndManager titleSndManager;

extern s32 gSavedStream;       /* sound number of the background sound; 0: none */
extern s32 gSavedStreamSlot;   /* its handle */
extern s32 gSavedStreamPosition; /* its volume, despite the name */

extern s32 TitleGdFsChangeDirRetry();
extern void TitleHeapFree(void *);
extern void MtxTransformFull(f32 *, f32 *);

s32 SoundAllocSlot(void);
s32 SoundStartInSlot(s32 handle, s32 sound);
s32 SoundPlay(s32 handle, s32 sound);
s32 SoundSetVolume(s32 handle, s32 volume, s32 time);
s32 SoundLimitGet(s32 key);
s32 SoundLimitSet(s32 key, s32 value);
s32 SoundGetStreamSlot(void);
s32 SoundGetStreamSound(void);

void SoundSetBankVolume(s32 bank, s32 volume, s32 time) {
    s32 i;
    SndStatus status;
    SndEmitter *emitter;
    s32 count = titleSndManager.emitterCount;

    for (i = 0; i < count; i++) {
        emitter = &titleSndManager.emitters[i];
        sdGetStatus(emitter->handle, &status);
        if (status.bank == bank) {
            emitter->volume = volume;
            SoundSetVolume(emitter->handle, volume, time);
        }
    }
    SoundLimitSet(bank, volume);
}

void SoundStopSlot(s32 handle) {
    SndSlot *slot;
    SndSlot *entry;

    if (handle >= 0 && handle < titleSndManager.slotCount) {
        slot = &titleSndManager.slots[handle];
        if (slot->used != 0) {
            slot->used = 0;
            /* matching quirk: the slot's address computed by hand */
            entry = (SndSlot *)(handle * 8 + (s32)titleSndManager.slots);
            entry->flags = 0;
            entry->sound = 0;
            mSdStop(handle);
        }
    }
}

void SoundStopAll(void) {
    SndSlot *slot;
    s32 i;
    SndStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if (sdGetStatus(i, &status) != SD_NO_HANDLE) {
                mSdStop(i);
            }
        }
        titleSndManager.slots[i].used = 0;
        /* matching quirk: the slot's address computed by hand */
        slot = (SndSlot *)(i * 8 + (s32)titleSndManager.slots);
        slot->flags = 0;
        slot->sound = 0;
    }
}

/* stops everything, remembering the background stream for SoundRestartSaved */
void SoundSuspend(void) {
    s32 i;
    s32 found = 0;
    SndStatus status;
    SndSlot *slot;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        slot = &titleSndManager.slots[i];
        if (slot->used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if (status.type == SD_TYPE_STREAM) {
                    if (status.bank == AMBIENT_BANK && found == 0) {
                        found = 1;
                        gSavedStreamSlot = i;
                        gSavedStream = slot->sound;
                        gSavedStreamPosition = (status.volume >> 8) - 1;
                    }
                } else if (!(titleSndManager.slots[i].flags & 1)) {
                    slot->used = 0;
                    slot->sound = 0;
                }
                mSdStop(i);
            }
        }
    }
    if (found == 0) {
        gSavedStream = 0;
    }
}

void SoundStopDriver(void) {
    s32 i;
    SndStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if (sdGetStatus(i, &status) != SD_NO_HANDLE) {
                sdStop(i);
            }
        }
    }
}

void SoundStopAllButStreams(void) {
    SndSlot *slot;
    s32 i;
    SndStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if (status.bank == AMBIENT_BANK) {
                    continue;
                }
                mSdStop(i);
            }
        } else {
            if (sdGetStatus(i, &status) != SD_NO_HANDLE) {
                mSdStop(i);
            }
        }
        titleSndManager.slots[i].used = 0;
        /* matching quirk: the slot's address computed by hand */
        slot = (SndSlot *)(i * 8 + (s32)titleSndManager.slots);
        slot->sound = 0;
        slot->flags = 0;
    }
}

s32 SoundGetStreamSound(void) {
    s32 i;
    SdStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if (sdGetStatus(i, &status) != SD_NO_HANDLE && status.type == SD_TYPE_STREAM) {
                return titleSndManager.slots[i].sound;
            }
        }
    }
}

s32 SoundGetStreamSlot(void) {
    s32 i;
    SdStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        if (titleSndManager.slots[i].used != 0) {
            if (sdGetStatus(i, &status) != SD_NO_HANDLE && status.type == SD_TYPE_STREAM) {
                return i;
            }
        }
    }
    return -1;
}

/* starts or stops the looping of the emitter known as `id` */
s32 SoundSetLoop(s32 id, s32 loop) {
    SdStatus status;
    s32 i;

    if (id == 0) {
        return; /* the value is left undefined */
    }
    for (i = 0; i < titleSndManager.emitterCount; i++) {
        SndEmitter *emitter = &titleSndManager.emitters[i];

        if (emitter->id == id) {
            if (loop != 0) {
                if (emitter->flags & SND_EMITTER_ACTIVE) {
                    return 1;
                }
                emitter->state = 0;
                emitter->flags |= SND_EMITTER_ACTIVE;
            } else {
                emitter->state = 0;
                emitter->flags &= ~SND_EMITTER_ACTIVE;
                if (sdGetStatus(emitter->handle, &status) != SD_NO_HANDLE) {
                    sdStop(emitter->handle);
                }
            }
            return 1;
        }
    }
    return 0;
}

void SoundFadeOutStreams(void) {
    s32 i;
    SndStatus status;
    SndSlot *slot;

    for (i = 0; i < SND_SLOTS; i++) {
        slot = &titleSndManager.slots[i];
        if (slot->used != 0) {
            if (sdGetStatus(i, &status) != SD_NO_HANDLE) {
                switch (status.type) {
                case SD_TYPE_STREAM:
                    if (status.bank != AMBIENT_BANK) {
                        SoundSetVolume(i, 0, 0x30);
                    }
                    break;
                case SD_TYPE_SAMPLE:
                    if (slot->used != 0) {
                        SoundSetVolume(i, 0, 0x30);
                    }
                    break;
                }
            }
        }
    }
}

/* stops the sounds of the scene and remembers the background sound */
void SoundSaveAmbientAndStop(void) {
    SdStatus status;
    s32 found = 0;
    s32 i;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        SndSlot *slot = &titleSndManager.slots[i];

        if (slot->used != 0) {
            sdGetStatus(i, &status);
            if (status.state > 0) {
                if ((s8)status.type == SD_TYPE_STREAM) {
                    if ((s8)status.attr == AMBIENT_BANK && found == 0) {
                        gSavedStreamSlot = i;
                        found = 1;
                        gSavedStream = slot->sound;
                        gSavedStreamPosition = (status.volume >> 8) - 1;
                    }
                } else {
                    if (!(titleSndManager.slots[i].flags & 1)) {
                        slot->used = 0;
                        slot->sound = 0;
                    }
                    sdStop(i);
                }
            }
        }
    }
    if (found == 0) {
        gSavedStream = 0;
    }
}

void SoundFadeStream(void) {
    SoundSetVolume(SoundGetStreamSound(), 0, 0xA);
}
