/* PARKED at score 2437: register allocation differs in the emitter loop. */
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Point;
typedef struct  {
    u8 pad0[8];
    Point position;
} Node;
typedef struct  {
    u8 pad0[0x24];
    Node *node;
} Listener;
typedef struct  {
    u8 pad0[2];
    s16 sound;
    s16 handle;
    s16 state;
    u16 timer;
    s16 shape;
    u16 flags;
    Node *parent;
    Point position;
    u8 pad20[4];
    s32 volume;
    u8 pad28[4];
    s32 delay;
    s16 distance;
    s16 height;
    s16 shake;
    s16 scatter;
    u8 pad38[0x50 - 0x38];
    Point heard;
    f32 jitter[3];
    s32 extra;
} Emitter;
typedef struct  {
    u8 used;
    u8 playing;
    s16 sound;
    u8 pad4[4];
} Voice;
typedef struct  {
    s32 count;
    Emitter *emitters;
    s32 unk8;
    Voice *voices;
} Emitters;
typedef struct  {
    s32 handle;
    s32 sound;
    f32 x;
    f32 y;
    f32 z;
} PlayRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
} OpenRequest;
typedef struct  {
    s8 state;
    u8 pad1[7];
    s32 position;
    s32 unkC;
} Status;
typedef struct  {
    u8 pad0[8];
    f32 y;
    u8 padC[0x48 - 0xC];
    f32 floor;
    u8 pad4C[4];
    f32 distance;
} Camera;
extern Emitters gSndManager;
extern f32 gSndDistanceScale;
extern f32 gSndDepthScale[];
extern s32 D_00237230;
extern Camera camField;
extern s32 gSndEmittersEnabled;
extern s32 D_002467E8;
extern double D_0023FFD0;

Listener *PartyMemberGet(s32 index);
s16 SndSlotAlloc(s16 handle);
void SndSetVolume(s32 handle, s32 volume, s32 time);
s32 SndGetStreamHandle(void);
void SndEmitterTrackPosition(Emitter *emitter, Vector *position);
void SndEmitterCylinderPosition(Emitter *emitter, Vector *position);
void MtxTransformFull();

void SndUpdateEmitters(void) {
    OpenRequest open;
    PlayRequest request;
    Status status;
    Point origin;
    Point facing;
    Vector position;
    Vector view;
    Status music;
    Listener *listener;
    s32 near = 0;
    s32 count;
    s32 i;
    s32 j;
    f32 base;
    listener = PartyMemberGet(0);
    count = gSndManager.count;
    facing.z = 1.0f;
    ((union { __typeof__(origin.x) v; char b; } *) &(origin.x))->v = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    facing.x = 0.0f;
    facing.y = 0.0f;
    (*((void (**)(Point *, Point *)) sdSetListener_3Slot))(&origin, &facing);
    (*((void (**)(f32)) func_0027A8B0_3Slot))(gSndDistanceScale);
    base = camField.distance;
    if (gSndEmittersEnabled != 0) {
        for (i = 0; i < count; i++) {
            Emitter *emitter = &gSndManager.emitters[i];
            f32 x;
            f32 y;
            f32 z;
            if (!(emitter->flags & 1)) {
                continue;
            }
            if (emitter->state == 0) {
                s32 handle = emitter->handle;
                if (handle == (-1)) {
                    handle = SndSlotAlloc(handle);
                    emitter->handle = handle;
                }
                open.handle = handle;
                open.sound = emitter->sound;
                open.unkC = 0;
                do {
                }
                while (0);
                open.unk8 = 0;
                if ((*((s32 (**)(OpenRequest *)) sdPrepare_3Slot))(&open) != 0) {
                    continue;
                }
                SndSetVolume(emitter->handle, emitter->volume, 0);
                gSndManager.voices[handle].playing = 1;
                gSndManager.voices[handle].used = 1;
                gSndManager.voices[handle].sound = emitter->sound;
                emitter->state = 1;
                emitter->timer = 0;
            }
            (*((void (**)(s32, Status *)) sdGetStatusSlot))(emitter->handle, &status);
            if (emitter->state >= 2) {
                if (((s16) (++emitter->timer)) >= (emitter->delay + emitter->extra)) {
                    if (emitter->flags & 0x20) {
                        emitter->extra = (s32) (((((f32) syRand()) * (1.0f / 32768.0f)) - 0.5f) * (((f32) emitter->scatter) * 2.0f));
                    }
                    emitter->timer = 0;
                    if (emitter->flags & 4) {
                        emitter->state = 0;
                        if (status.state > 0) {
                            sdStop(emitter->handle);
                        }
                        continue;
                    }
                }
            }
            emitter->state = 2;
            if (emitter->flags & 8) {
                if (((s16) emitter->timer) == 0) {
                    for (j = 0; j < 3; j++) {
                        emitter->jitter[j] = ((((f32) syRand()) * (1.0f / 32768.0f)) - 0.5f) * (((f32) emitter->shake) * 2.0f);
                    }
                }
            }
            if (emitter->parent != ((void *) 0)) {
                position.x = emitter->position.x + emitter->parent->position.x;
                position.y = emitter->position.y + emitter->parent->position.y;
                position.z = emitter->position.z + emitter->parent->position.z;
            } else {
                position.x = emitter->position.x;
                position.y = emitter->position.y;
                position.z = emitter->position.z;
            }
            switch (emitter->shape) {
                case 1:
                    SndEmitterTrackPosition(emitter, &position);
                    break;
                case 2:
                    SndEmitterCylinderPosition(emitter, &position);
                    break;
            }
            if (emitter->flags & 2) {
                Node *node = listener->node;
                f32 dx = position.x - node->position.x;
                f32 dy = position.y - node->position.y;
                f32 dz = position.z - node->position.z;
                if (njSqrt(((dx * dx) + (dy * dy)) + (dz * dz)) < D_0023FFD0) {
                    near = 1;
                }
            }
            if (emitter->height > 0) {
                f32 level = ((camField.y - camField.floor) * 0.25f) + camField.floor;
                position.y = level - ((level - position.y) / (*((f32 (**)(f32, f32)) powfSlot))(2.0f, (f32) emitter->height));
            }
            if (emitter->flags & 8) {
                position.x += emitter->jitter[0];
                position.y += emitter->jitter[1];
                position.z += emitter->jitter[2];
            }
            position.w = 1.0f;
            MtxTransformFull(&position, &view, request);
            view.w = 0.0f;
            request.handle = emitter->handle;
            x = view.x;
            y = -view.y;
            request.sound = emitter->sound;
            z = view.z - (base * (1.0f - gSndDepthScale[0]));
            do {
            }
            while (0);
            request.x = x;
            request.y = y;
            request.z = z;
            emitter->heard.x = x;
            emitter->heard.y = y;
            emitter->heard.z = z;
            if (emitter->distance > 0) {
                f32 scale = 1.0f / (*((f32 (**)(f32, f32)) powfSlot))(2.0f, ((f32) emitter->distance) * 0.2f);
                z *= scale;
                do {
                }
                while (0);
                x *= scale;
                y *= scale;
            }
            request.x = x;
            request.y = y;
            request.z = z;
            if ((((s16) emitter->timer) <= 0) || (!(emitter->flags & 4))) {
                if ((*((s32 (**)(PlayRequest *)) sdPlayAt_3Slot))(&request) != 0) {
                    sdStop(emitter->handle);
                }
            }
        }
        if ((near == 1) && (D_00237230 == 0)) {
            s32 handle = SndGetStreamHandle();
            (*((void (**)(s32, Status *)) sdGetStatusSlot))(handle, &music);
            D_002467E8 = (music.position >> 8) - 1;
            SndSetVolume(handle, 0xE6, 0xF5);
        } else
            if ((near == 0) && (D_00237230 == 1)) {
            SndSetVolume(SndGetStreamHandle(), D_002467E8, 0xF5);
        }
        D_00237230 = near;
    }
}
