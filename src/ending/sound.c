/*
 * The sound manager: the handles on the sound driver, the volume limit of each
 * sound bank, the sounds placed in a scene, and the background stream that is
 * set aside and resumed. The same module as the field's and the title's.
 */
#include "common.h"
#include "slots.h"
#include "snd_manager.h"
#include "sd_client.h"
#include "gdfs.h"

#define SND_EMITTERS 64
#define SND_SLOTS 64
#define SND_SLOTS_ALLOCATED 0x100
#define SND_LIMITS 16
#define AMBIENT_BANK 0xE /* streams of this bank are the background sound */

#define SD_TYPE_STREAM 4
#define SD_TYPE_SAMPLE 5

/* sdGetStatus's answer for a handle the driver does not have */
#define SD_NO_HANDLE -3

extern SndManager endingSndManager;
extern SndLimitTable gSoundLimits; /* endingSndManager.limits */

extern f32 gSoundDistanceScale; /* the distance scale in use */
extern f32 gSoundDepthScale[]; /* the depth scale in use */
extern s32 gSoundStreamDucked;   /* the stream is turned down for a near sound */
extern s32 gSoundEmittersRunning;   /* the emitters are running */
extern s32 gSoundDuckedVolume;   /* the stream's volume before that */

extern s32 gSavedStream;       /* sound number of the background sound; 0: none */
extern s32 gSavedStreamSlot;   /* its handle */
extern s32 gSavedStreamVolume; /* its volume, despite the name */
extern char gEndingSoundDirName[]; /* the sound files' directory */
extern char gEndingSoundBankName[]; /* and the bank file */

extern s32 EndingGdFsChangeDirRetry();
extern GdFsFile *EndingGdFsOpen();
extern u8 *EndingHeapAlloc(s32);
extern void EndingHeapFree(void *);
extern void MtxTransformFull(f32 *, f32 *);

s32 SoundAllocSlot(void);
s32 SoundStartInSlot(s32 handle, s32 sound);
s32 SoundPlay(s32 handle, s32 sound);
void SoundSetVolume(s32 handle, s32 volume, s32 time);
s32 SoundLimitGet(s32 key);
s32 SoundLimitSet(s32 key, s32 value);
s32 SoundGetStreamSlot(void);
s32 SoundGetStreamSound(void);

/* the manager */
SndManager *SoundGetManager(void) {
    return &endingSndManager;
}

/* sets the scale of distance in the positional sound */
void SoundSetDistanceScale(f32 scale) {
    gSoundDistanceScale = scale;
}

/* the distance scale */
f32 SoundGetDistanceScale(void) {
    return gSoundDistanceScale;
}

/* sets the depth scale */
void SoundSetDepthScale(f32 scale) {
    gSoundDepthScale[0] = scale;
}

/* the depth scale */
f32 SoundGetDepthScale(void) {
    return gSoundDepthScale[0];
}

/* says whether the emitters run */
void SoundSetEmittersRunning(s32 unused, s32 running) {
    gSoundEmittersRunning = running;
}

SndEmitter *SoundGetEmitter(s32 index) {
    if ((index < 0) || (index >= endingSndManager.emitterCount)) {
        return NULL;
    }
    return &endingSndManager.emitters[index];
}

s32 SoundGetEmitterCount(void) {
    return endingSndManager.emitterCount;
}

void SoundSetEmitterCount(s32 count) {
    endingSndManager.emitterCount = count;
}

s32 SoundAllocSlot(void) {
    s32 i;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        if (endingSndManager.slots[i].used == 0) {
            endingSndManager.slots[i].used = 1;
            return i;
        }
    }
    return -1;
}

s32 SoundIsSlotFree(s32 handle) {
    if (handle < 0) {
        return 0;
    }
    if (handle >= SND_SLOTS_ALLOCATED) {
        return 0;
    }
    return endingSndManager.slots[handle].used == 0;
}

/* frees the slots whose sound has ended and records the state of the others */
void SoundUpdateSlots(void) {
    s32 i;
    SndStatus status;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        SndSlot *slot = &endingSndManager.slots[i];

        if (sdGetStatus(i, &status) == 0 && status.state == 0 && !(slot->flags & 1)) {
            slot->used = 0;
            slot->sound = 0;
        }
        slot->state = status.state;
        slot->bank = status.bank;
        slot->position = 0;
        if (status.volume > 0) {
            slot->position = (status.volume >> 8) - 1;
        }
    }
}

s32 SoundLimitFind(s32 key) {
    s32 i;
    SndLimitTable *table = &gSoundLimits;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].key == key) {
            return i;
        }
    }
    return -1;
}

/* limits the volume of `key`'s sounds; always returns -1 */
s32 SoundLimitSet(s32 key, s32 value) {
    s32 i;
    SndLimitTable *table = &gSoundLimits;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].key == -1) {
            table->entries[i].key = key;
            table->entries[i].value = value;
            break;
        }
        if (table->entries[i].key == key) {
            table->entries[i].value = value;
            break;
        }
    }
    return -1;
}

s32 SoundLimitRemove(s32 key) {
    s32 i;
    SndLimitTable *table = &gSoundLimits;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].key == key) {
            table->entries[i].key = 0;
            table->entries[i].value = 0;
        }
    }
    return 0;
}

s32 SoundLimitGet(s32 key) {
    s32 i;
    SndLimitTable *table = &gSoundLimits;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].key == key) {
            return table->entries[i].value;
        }
    }
    return -1;
}

s32 SoundLimitClear(void) {
    s32 i;
    SndLimitTable *table = &gSoundLimits;

    for (i = 0; i < table->count; i++) {
        table->entries[i].key = -1;
        table->entries[i].value = 0;
    }
    return 0;
}

/* sends the sound bank to the driver and allocates the manager's tables */
s32 SoundInit(void) {
    GdFsFile *file;
    s32 i;
    s32 j;

    EndingGdFsChangeDirRetry(gEndingSoundDirName);
    file = EndingGdFsOpen(gEndingSoundBankName, 0);
    if (file != NULL) {
        s32 unused[4];
        SdStreamRequest request;
        s32 size;
        s32 sectors;

        gdFsGetFileSizeFile(file, &size);
        gdFsGetFileSctSizeFile(file, &sectors);
        gdFsReqDrvReadFile(file, sectors);
        request.handle = 0;
        request.sound = -1;
        request.lsn = file->lsn;
        request.sectors = sectors;
        sdPlayStreamRequest(&request);
        gdFsCloseFile(file);
        for (i = 0; i < 20; i++) {
            njWaitVSync();
        }
    }
    endingSndManager.emitterCount = 0;
    endingSndManager.emitters = (SndEmitter *)EndingHeapAlloc(SND_EMITTERS * sizeof(SndEmitter));
    endingSndManager.slots = (SndSlot *)EndingHeapAlloc(SND_SLOTS_ALLOCATED * sizeof(SndSlot));
    endingSndManager.slotCount = SND_SLOTS;
    for (j = 0; j < SND_SLOTS_ALLOCATED; j++) {
        SndSlot *slot = &endingSndManager.slots[j];

        slot->used = 0;
        slot->flags = 0;
        slot->sound = 0;
        slot->state = 0;
        slot->bank = 0;
        slot->position = 0;
    }
    endingSndManager.limits.count = SND_LIMITS;
    {
        SndManager *manager = &endingSndManager;

        for (j = 0; j < SND_LIMITS; j++) {
            manager->limits.entries[j].key = -1;
            manager->limits.entries[j].value = 0;
        }
    }
    return 0;
}

void SoundManagerFree(void) {
    SndManager *manager = &endingSndManager;

    EndingHeapFree(manager->emitters);
    EndingHeapFree(manager->slots);
}

/* starts, moves and stops the sounds placed in the scene; called every frame */
void SoundUpdateEmitters(void) {
    SdStreamRequest request;
    SdPlayAtRequest at;
    SdStatus status;
    f32 origin[3];
    f32 up[3];
    f32 point[4];
    f32 moved[4];
    SdStatus stream;
    SndEmitter *emitter;
    SdPlayAtRequest *play;
    f32 zero;
    f32 x;
    f32 y;
    f32 z;
    s32 count = endingSndManager.emitterCount;
    s32 handle;
    s32 i;
    s32 j;
    s32 near = 0;

    up[2] = 1.0f;
    origin[0] = 0;
    origin[1] = 0;
    origin[2] = 0;
    up[0] = 0;
    up[1] = 0;
    sdSetListener(origin, up);
    zero = 0.0f;
    sdSetDistanceScale(gSoundDistanceScale);
    if (gSoundEmittersRunning == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        emitter = &endingSndManager.emitters[i];
        if (!(emitter->flags & SND_EMITTER_ACTIVE)) {
            continue;
        }
        if (emitter->state == 0) {
            if (emitter->handle != -1) {
                handle = emitter->handle;
            } else {
                handle = SoundAllocSlot();
                emitter->handle = handle;
            }
            request.handle = handle;
            request.sound = emitter->sound;
            request.lsn = 0;
            request.sectors = 0;
            if (sdPlayStreamRequest(&request) != 0) {
                continue;
            }
            SoundSetVolume(emitter->handle, emitter->volume, 0);
            endingSndManager.slots[handle].used = 1;
            endingSndManager.slots[handle].sound = emitter->sound;
            endingSndManager.slots[handle].flags = 1;
            emitter->state = 1;
            emitter->time = 0;
        }
        sdGetStatus(emitter->handle, &status);
        if (emitter->state >= 2) {
            emitter->time++;
            if (((s16)emitter->time) >= (emitter->period + emitter->delay)) {
                if (emitter->flags & SND_EMITTER_RANDOM_PERIOD) {
                    emitter->delay = ((((f32)syRand()) * 0.000030517578f) - 0.5f) * (2.0f * ((f32)emitter->periodScatter));
                }
                emitter->time = 0;
                if (emitter->flags & SND_EMITTER_REPEAT) {
                    emitter->state = 0;
                    if (status.state > 0) {
                        sdStop(emitter->handle);
                    }
                    continue;
                }
            }
        }
        emitter->state = 2;
        if (emitter->flags & SND_EMITTER_SCATTER) {
            if (((s16)emitter->time) == 0) {
                for (j = 0; j < 3; j++) {
                    emitter->offset[j] = ((((f32)syRand()) * 0.000030517578f) - 0.5f) * (2.0f * ((f32)emitter->scatter));
                }
            }
            if (emitter->flags & SND_EMITTER_SCATTER) {
                point[0] += emitter->offset[0];
                point[1] += emitter->offset[1];
                point[2] += emitter->offset[2];
            }
        }
        point[3] = 1.0f;
        MtxTransformFull(point, moved);
        moved[3] = 0.0f;
        at.handle = emitter->handle;
        x = moved[0];
        y = -moved[1];
        at.sound = emitter->sound;
        z = moved[2] - (zero * (1.0f - gSoundDepthScale[0]));
        at.position[0] = x;
        at.position[1] = y;
        at.position[2] = z;
        emitter->position[0] = x;
        emitter->position[1] = y;
        emitter->position[2] = z;
        play = &at;
        if (emitter->rolloff > 0) {
            f32 scale = 1.0f / sdPowf(2.0f, emitter->rolloff);

            x *= scale;
            y *= scale;
            z *= scale;
        }
        at.position[0] = x;
        at.position[1] = y;
        at.position[2] = z;
        if ((((s16)emitter->time) <= 0) || (!(emitter->flags & SND_EMITTER_REPEAT))) {
            if (sdPlayAt(play) != 0) {
                sdStop(emitter->handle);
            }
        }
    }
    /* turn the background stream down while a near sound plays (nothing sets `near` here) */
    if (near == 1 && gSoundStreamDucked == 0) {
        s32 handle = SoundGetStreamSlot();

        sdGetStatus(handle, &stream);
        gSoundDuckedVolume = (stream.userVolume >> 8) - 1;
        SoundSetVolume(handle, 0xE6, 0xF5);
    } else if (near == 0 && gSoundStreamDucked == 1) {
        SoundSetVolume(SoundGetStreamSlot(), gSoundDuckedVolume, 0xF5);
    }
    gSoundStreamDucked = near;
}

/* plays `sound` as a stream on `handle`; returns the handle, or the driver's error */
s32 SoundStartInSlot(s32 handle, s32 sound) {
    SdStreamRequest request = { handle, sound, 0, 0 };
    s32 error;

    error = mSdPlayStream(&request);
    if (error != 0) {
        return error;
    }
    SoundSetVolume(handle, 0xFF, 0);
    endingSndManager.slots[handle].used = 1;
    endingSndManager.slots[handle].sound = sound;
    return handle;
}

/* the handle already playing `sound`, or else a new one */
s32 SoundPlayOnce(s32 sound) {
    s32 i;
    SndSlot *slot;
    SndStatus status;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        slot = &endingSndManager.slots[i];
        if (slot->used != 0 && slot->sound == sound) {
            /* matching quirk */
            do {
                if (slot->flags & 1) {
                    if (sdGetStatus(i, &status) != SD_NO_HANDLE) {
                        return i;
                    }
                    SoundStartInSlot(i, sound);
                    return i;
                }
                sdGetStatus(i, &status);
                if (status.type == SD_TYPE_STREAM) {
                    return i;
                }
            } while (0);
        }
    }
    SoundStartInSlot(SoundAllocSlot(), sound);
}

s32 SoundRestartSaved(void) {
    if (gSavedStream == 0) {
        return 0;
    }
    gSavedStreamSlot = SoundPlayOnce(gSavedStream);
}

/* starts the saved stream once it has loaded */
s32 SoundSavedStreamTick(void) {
    SndStatus status;

    if (gSavedStream == 0) {
        return 1;
    }
    sdGetStatus(gSavedStreamSlot, &status);
    if (status.state == SD_LOADING) {
        return 0;
    }
    if (status.state == SD_READY) {
        SoundPlay(gSavedStreamSlot, gSavedStream);
        SoundSetVolume(gSavedStreamSlot, gSavedStreamVolume, 0);
        return 1;
    }
}

s32 SoundPlay(s32 handle, s32 sound) {
    SdPlayRequest request = { handle, sound, 0, 0, 0 };
    s32 error = sdPlayRequest(&request);

    if (error == 0) {
        return 0;
    }
    mSdStop(handle);
    return error;
}
