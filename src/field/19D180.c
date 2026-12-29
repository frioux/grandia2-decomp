#include "common.h"
#include "slots.h"
#include "field_camera.h"
#include "field_party.h"
#include "sd_client.h"
#include "snd_manager.h"

extern SndManager gSndManager;
extern f32 gSndDistanceScale;
extern f32 gSndDepthScale[];
extern s32 gSndEmittersEnabled;

extern s32 gSndBackgroundDucked; /* the background sound is turned down */
extern s32 gSndDuckVolume; /* its volume before that */

s32 SndSlotAlloc(void);
s32 SndSetVolume(s32 handle, s32 volume, s32 time);
s32 SndGetStreamHandle(void);
void SndEmitterTrackPosition(SndEmitter *emitter, f32 *position);
void SndEmitterCylinderPosition(SndEmitter *emitter, f32 *position);
void MtxTransformFull(f32 *, f32 *);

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
