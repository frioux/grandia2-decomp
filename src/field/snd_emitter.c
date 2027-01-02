/*
 * Sound emitters in the world, ambient sounds, and playing a sound at a
 * place.
 */
#include "common.h"
#include "field_matrix.h"
#include "slots.h"
#include "snd_manager.h"
#include "field_msg.h"
#include "sd.h"
#include "field_camera.h"
#include "field_party.h"
#include "sd_client.h"

#define sdPlayAtRequest ((s32 (*)(void *))*(s32 *)sdPlayAt_3Slot)

typedef struct {
    f32 x, y, z, w;
} SndVector;

extern f32 gCamFieldEye[3]; /* where the sounds are heard from */
extern SndManager gSndManager;
extern f32 gSndDistanceScale;
extern f32 gSndDepthScale[]; /* one value; indexed where the code needs the address form */
extern s32 gSndEmittersEnabled;
extern s32 gSndBackgroundDucked; /* the background sound is turned down */
extern s32 gSndDuckVolume; /* its volume before that */
extern char gSndErrorText[];   /* error message buffer */
extern char gSndErrorFormat[]; /* its format */
extern SndSlot *gSndSlots; /* gSndManager.slots */
/* The sound the field keeps running (number 0: none), its handle and volume. */
extern s32 gSndAmbientNumber;
extern s32 gSndAmbientHandle;
extern s32 gSndAmbientVolume;
extern char gSndPlayErrorText[];
extern f32 gCamDistance;

f32 InvSqrt(f32);
s32 SndSlotAlloc(void);
s32 SndGetStreamHandle(void);
void NoteLogAdd(s32 code, char *note);
s32 SndLimitGet(s32 type);

void SndEmitterCylinderPosition(SndEmitter *emitter, f32 *position);
s32 SndEmitterSetVolume(s32 handle, s32 sound);
s32 SndAssign(s32 handle, s32 sound);

/* The point of a track nearest the listener, relative to `position`. */
void SndEmitterTrackPosition(SndEmitter *emitter, f32 *position) {
    f32 *p;
    f32 ax, ay, az;
    f32 bx, by, bz;
    f32 ex, ey, ez;
    f32 dx, dy, dz;
    f32 length, inverse, t;

    p = position;
    ax = emitter->from[0];
    ay = emitter->from[1];
    az = emitter->from[2];
    ax += *p++;
    ay += *p++;
    az += *p;
    p = emitter->to;
    bx = *p++;
    by = *p++;
    bz = *p;
    p = position;
    bx += *p++;
    by += *p++;
    bz += *p;
    p = gCamFieldEye;
    ex = *p++;
    ey = *p++;
    ez = *p;
    ex -= ax;
    ey -= ay;
    ez -= az;
    dx = bx - ax;
    dy = by - ay;
    dz = bz - az;
    length = sqrtf(dx * dx + dy * dy + dz * dz);
    inverse = 1.0f / length;
    dx *= inverse;
    dy *= inverse;
    dz *= inverse;
    t = dx * ex + dy * ey + dz * ez;
    if (t < 0.0f) {
        position[0] = ax;
        position[1] = ay;
        position[2] = az;
    } else if (length < t) {
        position[0] = bx;
        position[1] = by;
        position[2] = bz;
    } else {
        dx *= t;
        dy *= t;
        dz *= t;
        dx += ax;
        dy += ay;
        dz += az;
        p = position;
        *p++ = dx;
        *p++ = dy;
        *p++ = dz;
    }
}

/* The point of a cylinder nearest the listener, relative to `position`. */
void SndEmitterCylinderPosition(SndEmitter *emitter, f32 *position) {
    f32 *p;
    f32 x, y, z;
    f32 dx, dy, dz;
    f32 nx, ny, nz;
    f32 vx, vy, vz;
    f32 radius, t, squared, length, inverse;

    p = position;
    x = *p++;
    y = *p++;
    z = *p;
    p = gCamFieldEye;
    dx = *p++;
    dy = *p++;
    dz = *p;
    dx -= x;
    dy -= y;
    dz -= z;
    radius = emitter->to[0];
    nx = emitter->from[0];
    ny = emitter->from[1];
    nz = emitter->from[2];
    t = nx * dx + ny * dy + nz * dz;
    if (t < 0.0f) {
        t = -sqrtf(fabsf(t));
    } else {
        t = sqrtf(t);
    }
    vx = dx - nx * t;
    vy = dy - ny * t;
    vz = dz - nz * t;
    squared = vx * vx + vy * vy + vz * vz;
    length = sqrtf(squared);
    inverse = InvSqrt(squared);
    if (length <= radius) {
        p = position;
        x += vx;
        y += vy;
        z += vz;
        *p++ = x;
        *p++ = y;
        *p = z;
    } else {
        p = position;
        t = inverse * radius;
        vx *= t;
        vy *= t;
        vz *= t;
        x += vx;
        y += vy;
        z += vz;
        *p++ = x;
        *p++ = y;
        *p = z;
    }
}

void SndFadeOutEmitters(void) {
    s32 i;
    s32 n = gSndManager.emitterCount;
    u8 unused[0x20]; /* the frame has room for it */
    SdStatus status;

    for (i = 0; i < n; i++) {
        SndEmitter *e = &gSndManager.emitters[i];

        if ((e->flags & 1) && e->handle != -1) {
            sdGetStatus(e->handle, &status);
            if (status.state > 0) {
                SndSetVolume(e->handle, 0, 0x64);
            }
        }
    }
}

void SndRestoreEmitters(void) {
    s32 i;
    s32 n = gSndManager.emitterCount;
    u8 unused[0x20]; /* the frame has room for it */
    SdStatus status;

    for (i = 0; i < n; i++) {
        SndEmitter *e = &gSndManager.emitters[i];

        if ((e->flags & 1) && e->handle != -1) {
            sdGetStatus(e->handle, &status);
            if (status.state > 0) {
                SndSetVolume(e->handle, 0xFF, 0);
            }
        }
    }
}

/* starts, moves and stops the sounds placed in the map; called every frame */
void SndUpdateEmitters(void) {
    SdStreamRequest request;
    SdPlayAtRequest at;
    SdStatus status;
    f32 origin[4];
    f32 up[4];
    f32 point[4];
    f32 moved[4];
    SdStatus stream;
    SndEmitter *emitter;
    SdPlayAtRequest *play;
    f32 depth;
    f32 x;
    f32 y;
    f32 z;
    FieldActor *leader = PartyMemberGet(0);
    s32 count = gSndManager.emitterCount;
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
    sdSetDistanceScale(gSndDistanceScale);
    depth = camField.dist;
    if (gSndEmittersEnabled == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        emitter = &gSndManager.emitters[i];
        if (!(emitter->flags & SND_EMITTER_ACTIVE)) {
            continue;
        }
        if (emitter->state == 0) {
            if (emitter->handle != -1) {
                handle = emitter->handle;
            } else {
                handle = SndSlotAlloc();
                emitter->handle = handle;
            }
            request.handle = handle;
            request.sound = emitter->sound;
            request.lsn = 0;
            request.sectors = 0;
            if (sdPlayStreamRequest(&request) != 0) {
                continue;
            }
            SndSetVolume(emitter->handle, emitter->volume, 0);
            gSndManager.slots[handle].used = 1;
            gSndManager.slots[handle].sound = emitter->sound;
            gSndManager.slots[handle].flags = 1;
            emitter->state = 1;
            emitter->time = 0;
        }
        sdGetStatus(emitter->handle, &status);
        if (emitter->state >= 2) {
            emitter->time++;
            if ((s16)emitter->time >= emitter->period + emitter->delay) {
                if (emitter->flags & SND_EMITTER_RANDOM_PERIOD) {
                    emitter->delay = ((f32)syRand() * 0.000030517578f - 0.5f) * (2.0f * (f32)emitter->periodScatter);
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
            if ((s16)emitter->time == 0) {
                for (j = 0; j < 3; j++) {
                    emitter->offset[j] = ((f32)syRand() * 0.000030517578f - 0.5f) * (2.0f * (f32)emitter->scatter);
                }
            }
        }
        if (emitter->parent != 0) {
            point[0] = emitter->origin[0] + emitter->parent->pos[0];
            point[1] = emitter->origin[1] + emitter->parent->pos[1];
            point[2] = emitter->origin[2] + emitter->parent->pos[2];
        } else {
            point[0] = emitter->origin[0];
            point[1] = emitter->origin[1];
            point[2] = emitter->origin[2];
        }
        switch (emitter->shape) {
        case SND_SHAPE_POINT:
            break;
        case SND_SHAPE_TRACK:
            SndEmitterTrackPosition(emitter, point);
            break;
        case SND_SHAPE_CYLINDER:
            SndEmitterCylinderPosition(emitter, point);
            break;
        }
        if (emitter->flags & SND_EMITTER_DUCKS) {
            f32 dx = point[0] - leader->model->pos[0];
            f32 dy = point[1] - leader->model->pos[1];
            f32 dz = point[2] - leader->model->pos[2];

            if (njSqrt(dx * dx + dy * dy + dz * dz) < 500.0) {
                near = 1;
            }
        }
        if (emitter->height > 0) {
            f32 level = (camField.eye[1] - camField.lookAt[1]) * 0.25f + camField.lookAt[1];
            f32 above = level - point[1];

            point[1] = level - above / sdPowf(2.0f, emitter->height);
        }
        if (emitter->flags & SND_EMITTER_SCATTER) {
            point[0] += emitter->offset[0];
            point[1] += emitter->offset[1];
            point[2] += emitter->offset[2];
        }
        point[3] = 1.0f;
        MtxTransformFull(point, moved);
        moved[3] = 0.0f;
        at.handle = emitter->handle;
        x = moved[0];
        y = -moved[1];
        at.sound = emitter->sound;
        z = moved[2] - depth * (1.0f - gSndDepthScale[0]);
        at.position[0] = x;
        at.position[1] = y;
        at.position[2] = z;
        emitter->position[0] = x;
        emitter->position[1] = y;
        emitter->position[2] = z;
        play = &at;
        if (emitter->rolloff > 0) {
            f32 scale = 1.0f / sdPowf(2.0f, emitter->rolloff * 0.2f);

            x *= scale;
            y *= scale;
            z *= scale;
        }
        at.position[0] = x;
        at.position[1] = y;
        at.position[2] = z;
        if ((s16)emitter->time <= 0 || !(emitter->flags & SND_EMITTER_REPEAT)) {
            if (sdPlayAt(play) != 0) {
                sdStop(emitter->handle);
            }
        }
    }
    /* turn the background sound down while a near sound plays */
    if (near == 1 && gSndBackgroundDucked == 0) {
        s32 handle = SndGetStreamHandle();

        sdGetStatus(handle, &stream);
        gSndDuckVolume = (stream.userVolume >> 8) - 1;
        SndSetVolume(handle, 0xE6, 0xF5);
    } else if (near == 0 && gSndBackgroundDucked == 1) {
        SndSetVolume(SndGetStreamHandle(), gSndDuckVolume, 0xF5);
    }
    gSndBackgroundDucked = near;
}

/* Prepares `sound` on slot `handle`. */
s32 SndEmitterSetVolume(s32 handle, s32 sound) {
    struct {
        s32 handle;
        s32 sound;
        s32 unused[2];
    } request;
    s32 error;

    request.handle = handle;
    request.sound = sound;
    request.unused[0] = 0;
    request.unused[1] = 0;
    error = sdPrepare(&request);
    if (error == 0) {
        SndSetVolume(handle, 0xFF, 0);
        gSndManager.slots[handle].used = 1;
        gSndManager.slots[handle].sound = sound;
        return handle;
    }
    sysSprintf(gSndErrorText, gSndErrorFormat, sound);
    NoteLogAdd(0x70000, gSndErrorText);
    return error;
}

/* A handle with `sound` on it or being loaded: one that has it already, else a
 * free one. */
s32 SndAlloc(s32 sound) {
    SdStatus status;
    s32 i;
    s32 free;

    for (i = 0; i < gSndManager.slotCount; i++) {
        SndSlot *slot = (SndSlot *)((s32)gSndManager.slots + i * sizeof(SndSlot));
        do { /* matching quirk */
        } while (0); /* emits nothing; the disc's registers need it */
        if (slot->used != 0 && slot->sound == sound) {
            if (slot->flags & 1) {
                if (sdGetStatus(i, &status) == -3) {
                    SndEmitterSetVolume(i, sound);
                }
                return i;
            }
            sdGetStatus(i, &status);
            if (status.type == 4) {
                return i;
            }
        }
    }
    free = SndSlotAlloc();
    if (free == -1) {
        NoteLogAdd(0x70000, 0);
        return -1;
    }
    return SndEmitterSetVolume(free, sound);
}

/* The same for a given handle. */
s32 SndAssign(s32 handle, s32 sound) {
    SdStatus status;
    s32 i; /* never set: the copy of SndAlloc this is kept its loop variable */
    SndSlot *slot = (SndSlot *)((s32)gSndSlots + handle * sizeof(SndSlot));

    if (slot->used != 0 && slot->sound == sound) {
        if (slot->flags & 1) {
            if (sdGetStatus(i, &status) == -3) {
                SndEmitterSetVolume(i, sound);
            }
            return i;
        }
        /* the loop emits nothing; the disc's registers need it */
        do {
            sdGetStatus(i, &status);
            if (status.type == 4) {
                return i;
            }
        } while (0);
    }
    return SndEmitterSetVolume(handle, sound);
}

/* loads the ambient sound again after it was stopped */
s32 SndResumeAmbient(void) {
    if (gSndAmbientNumber != 0) {
        SndAssign(gSndAmbientHandle, gSndAmbientNumber);
        SndSetVolume(gSndAmbientHandle, gSndAmbientVolume, 0);
    } else {
        return 0;
    }
}

/* Starts that sound once it has loaded and restarts it when it has ended;
 * 1 when there is nothing left to wait for. */
s32 SndAmbientTick(void) {
    SdStatus status;

    if (gSndAmbientNumber == 0) {
        return 1;
    }
    if (sdGetStatus(gSndAmbientHandle, &status) < 0) {
        NoteLogAdd(0x70001, 0);
        return 1;
    }
    if (status.result == 10 || status.result == 11) {
        sdStop(gSndAmbientHandle);
        SndResumeAmbient();
        return 0;
    }
    if (status.state == SD_LOADING) {
        return 0;
    }
    if (status.state == SD_READY) {
        SndPlay(gSndAmbientHandle, gSndAmbientNumber);
        return 1;
    }
}

/* Starts `sound`, loaded on `handle`. */
s32 SndPlay(s32 handle, s32 sound) {
    struct {
        s32 handle;
        s32 sound;
        s32 volume, pan, unk10;
    } request;
    s32 error;
    s32 bad;

    bad = 0;
    if (handle < 0) {
        bad++;
    }
    if (handle >= 0x40) {
        bad++;
    }
    if (bad) {
        NoteLogAdd(0x70002, gSndPlayErrorText);
        return -1;
    }
    request.sound = sound;
    request.handle = handle;
    request.volume = 0;
    request.pan = 0;
    request.unk10 = 0;
    error = sdPlayFn(&request);
    if (error == 0) {
        return 0;
    }
    sdStopFn(handle);
    NoteLogAdd(0x70002, 0);
    return error;
}

s32 SndPlayAt(s32 handle, s32 sound, f32 *position) {
    struct {
        s32 handle;
        s32 sound;
        f32 x, y, z;
    } request;
    SndVector v;
    f32 base;
    s32 error;
    s32 bad;

    bad = 0;
    if (handle < 0) {
        bad++;
    }
    if (handle >= 0x40) {
        bad++;
    }
    if (bad) {
        NoteLogAdd(0x70002, gSndPlayErrorText);
        return -1;
    }
    {
        f32 z = position[2];
        f32 y = position[1];
        f32 x = position[0];
        v.w = 1.0f;
        base = gCamDistance;
        v.x = x;
        v.y = y;
        v.z = z;
    }
    MtxTransformFull((f32 *)&v, (f32 *)&v);
    request.x = v.x;
    request.y = -v.y;
    request.z = v.z - base * (1.0f - gSndDepthScale[0]);
    request.sound = sound;
    request.handle = handle;
    error = sdPlayAtRequest(&request);
    if (error == 0) {
        return 0;
    }
    sdStop(handle);
    if (error == -8) {
        return 0;
    }
    NoteLogAdd(0x70002, 0);
    return error;
}
