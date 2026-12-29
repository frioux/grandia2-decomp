#include "common.h"
#include "slots.h"

typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
} Stream17C078;
typedef struct  {
    s32 handle;
    s32 sound;
    f32 position[3];
} PlayAt17C078;
typedef struct  {
    s8 state;
    s8 pad[7];
    s32 position;
    s8 pad2[4];
} Status17C078;
typedef struct  {
    s16 unk0;
    s16 sound;
    s16 handle;
    s16 state;
    u16 time;
    u16 unkA;
    u16 flags;
    u8 unkE[0x16];
    s32 volume;
    s32 unk28;
    s32 period;
    s16 rolloff;
    u8 unk32[2];
    s16 jitter;
    s16 periodJitter;
    u8 unk38[0x18];
    f32 position[3];
    f32 offset[3];
    s32 delay;
} Voice17C078;
typedef struct  {
    s8 used;
    u8 unk1;
    s16 sound;
    u8 unk4[4];
} Slot17C078;
typedef struct  {
    s32 count;
    Voice17C078 *voices;
    s32 slotCount;
    Slot17C078 *slots;
} Work17C078;
extern f32 D_0017FBB0;
extern f32 D_0017FBB4[];
extern s32 D_001831A0;
extern s32 D_00183230;
extern s32 D_0017FBB8;
extern Work17C078 endingSndManager;
extern s32 SoundAllocSlot();
extern void SoundSetVolume(s32, s32, s32);
extern s32 SoundGetStreamSlot(void);
extern void MtxTransformFull(f32 *, f32 *);

void SoundUpdateEmitters(void) {
    Stream17C078 request;
    PlayAt17C078 at;
    Status17C078 status;
    f32 origin[3];
    f32 up[3];
    f32 point[4];
    f32 moved[4];
    Status17C078 query;
    Voice17C078 *voice;
    PlayAt17C078 *play;
    f32 zero;
    f32 x;
    f32 y;
    f32 z;
    s32 count = endingSndManager.count;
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
    (*((void (**)(f32 *, f32 *)) sdSetListener_3Slot))(origin, up);
    zero = 0.0f;
    (*((s32 (**)(f32)) func_0027A8B0_3Slot))(D_0017FBB0);
    if (D_001831A0 == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        voice = &endingSndManager.voices[i];
        if (!(voice->flags & 1)) {
            continue;
        }
        if (voice->state == 0) {
            if (voice->handle != -1) {
                handle = voice->handle;
            } else {
                handle = SoundAllocSlot();
                voice->handle = handle;
            }
            request.handle = handle;
            request.sound = voice->sound;
            request.unk8 = 0;
            request.unkC = 0;
            if (((s32 (*)(Stream17C078 *))*(s32 *)sdPrepare_3Slot)(&request) != 0) {
                continue;
            }
            SoundSetVolume(voice->handle, voice->volume, 0);
            endingSndManager.slots[handle].used = 1;
            endingSndManager.slots[handle].sound = voice->sound;
            endingSndManager.slots[handle].unk1 = 1;
            voice->state = 1;
            voice->time = 0;
        }
        (*((s32 (**)(s32, Status17C078 *)) sdGetStatusSlot))(voice->handle, &status);
        if (voice->state >= 2) {
            voice->time++;
            if (((s16) voice->time) >= (voice->period + voice->delay)) {
                if (voice->flags & 0x20) {
                    voice->delay = ((((f32) syRand()) * 0.000030517578f) - 0.5f) * (2.0f * ((f32) voice->periodJitter));
                }
                voice->time = 0;
                if (voice->flags & 4) {
                    voice->state = 0;
                    if (status.state > 0) {
                        sdStop(voice->handle);
                    }
                    continue;
                }
            }
        }
        voice->state = 2;
        if (voice->flags & 8) {
            if (((s16) voice->time) == 0) {
                for (j = 0; j < 3; j++) {
                    voice->offset[j] = ((((f32) syRand()) * 0.000030517578f) - 0.5f) * (2.0f * ((f32) voice->jitter));
                }
            }
            if (voice->flags & 8) {
                point[0] += voice->offset[0];
                point[1] += voice->offset[1];
                point[2] += voice->offset[2];
            }
        }
        point[3] = 1.0f;
        MtxTransformFull(point, moved);
        moved[3] = 0.0f;
        at.handle = voice->handle;
        x = moved[0];
        y = -moved[1];
        at.sound = voice->sound;
        z = moved[2] - (zero * (1.0f - D_0017FBB4[0]));
        at.position[0] = x;
        at.position[1] = y;
        at.position[2] = z;
        voice->position[0] = x;
        voice->position[1] = y;
        voice->position[2] = z;
        play = &at;
        if (voice->rolloff > 0) {
            f32 scale = 1.0f / (*((f32 (**)(f32, f32)) powfSlot))(2.0f, voice->rolloff);
            x *= scale;
            y *= scale;
            z *= scale;
        }
        at.position[0] = x;
        at.position[1] = y;
        at.position[2] = z;
        if ((((s16) voice->time) <= 0) || (!(voice->flags & 4))) {
            if ((*((s32 (**)(PlayAt17C078 *)) sdPlayAt_3Slot))(play) != 0) {
                sdStop(voice->handle);
            }
        }
    }
    if (near == 1 && D_0017FBB8 == 0) {
        s32 handle = SoundGetStreamSlot();

        (*((s32 (**)(s32, Status17C078 *)) sdGetStatusSlot))(handle, &query);
        D_00183230 = (query.position >> 8) - 1;
        SoundSetVolume(handle, 0xE6, 0xF5);
    } else if (near == 0 && D_0017FBB8 == 1) {
        SoundSetVolume(SoundGetStreamSlot(), D_00183230, 0xF5);
    }
    D_0017FBB8 = near;
}
