// Parked: score 1655. The voice update; some registers and the debug branch differ.
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
} Stream183BC8;
typedef struct  {
    s32 handle;
    s32 sound;
    f32 position[3];
} PlayAt183BC8;
typedef struct  {
    s8 state;
    s8 pad[7];
    s32 position;
    s8 pad2[4];
} Status183BC8;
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
} Voice183BC8;
typedef struct  {
    s8 used;
    u8 unk1;
    s16 sound;
    u8 unk4[4];
} Slot183BC8;
typedef struct  {
    s32 count;
    Voice183BC8 *voices;
    s32 slotCount;
    Slot183BC8 *slots;
} Work183BC8;
extern f32 D_0017FBB0;
extern f32 D_0017FBB4[];
extern s32 D_0017FBB8;
extern Work183BC8 endingSndManager;
extern s32 SoundAllocSlot();
extern void SoundSetVolume();
extern s32 SoundGetStreamSlot(void);
extern void MtxTransformFull();

void SoundUpdateEmitters(void) {
    Stream183BC8 request;
    PlayAt183BC8 at;
    Status183BC8 status;
    s32 origin[3];
    s32 up[3];
    f32 point[4];
    f32 moved[4];
    Status183BC8 query;
    Voice183BC8 *voice;
    f32 zero = 0.0f;
    f32 x;
    f32 y;
    f32 z;
    s32 count = endingSndManager.count;
    s32 handle;
    s32 i;
    s32 j;
    s32 off = 1;
    *((f32 *) (&up[2])) = 1.0f;
    origin[0] = 0;
    origin[1] = 0;
    origin[2] = 0;
    up[0] = 0;
    up[1] = 0;
    (*((void (**)(s32 *, s32 *)) sdSetListener_3Slot))(origin, up);
    (*((s32 (**)(f32)) func_0027A8B0_3Slot))(D_0017FBB0);
    if ((*((s32 *) 0x18F078)) == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        voice = &endingSndManager.voices[i];
        if (!(voice->flags & 1)) {
            continue;
        }
        if (voice->state == 0) {
            handle = voice->handle;
            if (handle == (-1)) {
                handle = SoundAllocSlot();
                voice->handle = handle;
            }
            request.handle = handle;
            request.sound = voice->sound;
            request.unk8 = 0;
            request.unkC = 0;
            if (((s32 (*)(Stream183BC8 *)) (*((s32 *) 0x102220)))(&request) != 0) {
                continue;
            }
            SoundSetVolume(voice->handle, voice->volume, 0);
            endingSndManager.slots[handle].used = 1;
            endingSndManager.slots[handle].unk1 = 1;
            endingSndManager.slots[handle].sound = voice->sound;
            voice->state = 1;
            voice->time = 0;
        }
        (*((s32 (**)(s32, Status183BC8 *)) sdGetStatusSlot))(voice->handle, &status);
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
                for (j = 2; j >= 0; j--) {
                    voice->offset[2 - j] = ((((f32) (*((s32 (**)()) syRandSlot))(at)) * 0.000030517578f) - 0.5f) * (2.0f * ((f32) voice->jitter));
                }
            }
            if (voice->flags & 8) {
                point[0] += voice->offset[0];
                point[1] += voice->offset[1];
                point[2] += voice->offset[2];
            }
        }
        point[3] = 1.0f;
        MtxTransformFull(point, moved, at);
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
            if ((*((s32 (**)(PlayAt183BC8 *)) sdPlayAt_3Slot))(&at) != 0) {
                sdStop(voice->handle);
            }
        }
    }
    asm volatile("li %0, 1" : "=r"(off));
    if ((!off) && (D_0017FBB8 == 0)) {
        handle = SoundGetStreamSlot();
        (*((s32 (**)(s32, Status183BC8 *)) sdGetStatusSlot))(handle, &query);
        *((s32 *) 0x18F108) = (query.position >> 8) - 1;
        SoundSetVolume(handle, 0xE6, 0xF5);
    } else
        if (D_0017FBB8 == 1) {
        SoundSetVolume(SoundGetStreamSlot(), *((s32 *) 0x18F108));
    }
    D_0017FBB8 = 0;
}
