/* The sound driver: playing and stopping sounds. */
/* G: 8 */
#include "common.h"
#include "sd.h"
#include "fs.h"

/* GR2.IDX */
typedef struct {
    s32 handle;
    s32 sound;
    s32 volume;
    s32 pan;
    s32 unk10[4];
} SdPlayRequest;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SdVector;

typedef struct {
    s32 handle;
    s32 sound;
    SdVector position;
} SdPlayAtRequest;

typedef struct {
    s32 handle;
    u32 volume;
    u32 fade;
} SdVolumeRequest;

extern IopStatus *sndIopStatus;
extern s32 sndSeVoiceVol[24];
/* loudness of each voice */
extern s32 sndSeVoiceTimer[24];
extern s8 sndSeVoiceState[24];
extern s32 sndSeVoiceType[24];
extern SdHandle *sndSeVoiceHandle[24];
extern s32 iopCommand(s32, s32, s32, s32);
extern s32 sdAllocVoice(s32 loudness);
extern s32 sdRelease(SdHandle *h);
extern void sdPanVolume(s32 base, s32 gain, s32 volume, s32 pan, s32 *left, s32 *right);
extern SdVector sndListenerPos;
extern s32 sndListenerAngle;
extern f32 sndDistanceScale;
extern u8 sdAngle(f32 x, f32 z);
extern s8 sndPaused;
/* listener position */
extern SdVector sndListenerDir;
extern s32 sndVolumeCurve[256];

void func_0027A198(SdHandle *h) {
}

/* Starts (or re-pans) the sound of a handle that has been prepared. */
s32 sdPlay(SdPlayRequest *request) {
    SdHandle *h;
    SdSound *sound;
    s32 left, right;
    s32 bank;
    s32 base;
    s32 pitch;
    s32 voice;

    h = sdFindHandle(request->handle);
    if (request->handle == 9) {
        if (h == NULL) {
            return -7;
        }
        func_0027A198(h);
    }
    if (h == NULL) {
        return -7;
    }
    sound = &sdSoundTable[request->sound];
    {
        s32 b = sound->bank;

        bank = b & 0xF;
    }
    switch (h->state) {
    case 3:
        switch (h->type) {
        case 5:
            if (sndIopStatus->bankState[bank] == 0) {
                return -2;
            }
            if (request->volume >= 256) {
                if (sdRelease(h) < 0) {
                    return -2;
                }
                return -8;
            }
            {
                s16 v = sound->u.s.volume;
                base = v & 0x7FFF;
            }
            sdPanVolume(base < 10001 ? base : 10000, h->gain, request->volume, request->pan, &left, &right);
            pitch = h->volume - request->volume;
            pitch = h->doppler * pitch + 0x10000;
            if (pitch != h->pitch || h->left != left || h->right != right) {
                iopCommand(0x238, (h->voice << 24) | pitch, (bank << 16) | (s8)h->sample, (left << 16) | right);
                h->pitch = pitch;
                h->left = left;
                sndSeVoiceVol[h->voice] = left + right;
                h->right = right;
            }
            h->volume = request->volume;
            h->pan = request->pan;
            break;
        case 10:
            break;
        default:
            return -4;
        }
        break;
    case 0:
    case 1:
    case 2:
        h->handle = request->handle;
        switch (sound->type & 0x7F) {
        case 5:
            if (sndIopStatus->bankState[bank] != 2) {
                return -2;
            }
            if (request->volume >= 256) {
                return -8;
            }
            if (!(sound->type & 0x80)) {
                return -1;
            }
            if (h->state == 0) {
                h->fadeIndex = 0;
                h->gain = 10000;
                h->target = 10000;
                h->doppler = 0x100;
            }
            {
                s16 v = sound->u.s.volume;
                base = v & 0x7FFF;
            }
            if (base > 10000) {
                base = 10000;
            }
            sdPanVolume(base, h->gain, request->volume, request->pan, &left, &right);
            voice = sdAllocVoice(left + right);
            if (voice < 0) {
                return -7;
            }
            h->type = sound->type & 0x7F;
            h->attr = sound->attr;
            h->sample = sound->sample;
            h->base = base;
            h->bank = bank;
            h->volume = request->volume;
            h->pan = request->pan;
            h->sound = request->sound;
            h->pitch = 0x10000;
            if (iopCommand(0x210, voice, (bank << 16) | (s8)h->sample, (left << 16) | right) != 0) {
            h->left = left;
            h->right = right;
            h->position = 0;
            h->voice = voice;
            sndSeVoiceHandle[voice] = h;
            sndSeVoiceVol[voice] = left + right;
            sndSeVoiceType[voice] = h->type;
            sndSeVoiceTimer[voice] = h->duration = sound->u.s.duration;
            sndSeVoiceState[voice] = 1;
            h->state = 3;
            } else {
                return -0xB;
            }
            break;
        case 4:
            if (h->state > 0) {
                h->handle = request->handle;
                h->position = 0;
                h->sample = 1;
                break;
            }
            return -2;
        case 10:
            break;
        default:
            return -1;
        }
        break;
    }
    h->sound = request->sound;
    return 0;
}

/* Plays a sound at a position: volume from the distance to the listener, pan
 * from the direction. */
s32 sdPlayAt(SdPlayAtRequest *request) {
    SdPlayRequest play;
    f32 x = request->position.x - sndListenerPos.x;
    f32 y = request->position.y - sndListenerPos.y;
    f32 z;

    play.handle = request->handle;
    play.sound = request->sound;
    z = request->position.z - sndListenerPos.z;
    play.volume = sqrtf(x * x + y * y + z * z) * sndDistanceScale * 0.00390625f;
    play.pan = (sdAngle(x, z) - sndListenerAngle) & 0xFF;
    return sdPlay(&play);
}

s32 sdUnused0(void) {
    return 0;
}

s32 sdStop(s32 handle) {
    SdHandle *h;

    h = sdFindHandle(handle);
    if (h == NULL) {
        return -3;
    }
    return sdRelease(h);
}

/* Reports a handle's state, type and, while it plays, position. */
s32 sdGetStatus(s32 handle, SdStatus *status) {
    SdHandle *h;

    if (status == NULL) {
        return -9;
    }
    status->state = 0;
    status->attr = 0;
    status->userVolume = 0;
    status->volume = 0;
    status->position = -1;
    status->type = -1;
    h = sdFindHandle(handle);
    if (h == NULL) {
        return -3;
    }
    status->state = h->state;
    if (h->state == 3) {
        status->position = h->position;
    }
    status->attr = h->attr;
    status->type = h->type;
    status->userVolume = h->userVolume;
    status->volume = h->userVolume;
    switch (h->type) {
    case 5:
    case 10:
        status->result = h->voice;
        break;
    case 4:
        status->result = sndIopStatus->sound[h->bank].state;
        break;
    }
    return 0;
}

s32 sdPause(s32 pause) {
    if (pause == 1) {
        if (iopCommand(0x240, 0, 0, 0) == 0) {
            return -0xB;
        }
        sndPaused = pause;
    } else {
        if (iopCommand(0x241, 0, 0, 0) == 0) {
            return -0xB;
        }
        sndPaused = 0;
    }
    return 0;
}

s32 sdSetListener(SdVector *position, SdVector *direction) {
    sndListenerPos.x = position->x;
    sndListenerPos.y = position->y;
    sndListenerPos.z = position->z;
    sndListenerDir.x = direction->x;
    sndListenerDir.y = direction->y;
    sndListenerDir.z = direction->z;
    sndListenerAngle = sdAngle(sndListenerDir.x, sndListenerDir.z);
    return 0;
}

s32 sdSetDistanceScale(f32 fparg0) {
    sndDistanceScale = fparg0;
    return 0;
}

s32 sdSetVolume(SdVolumeRequest *request) {
    SdHandle *h;

    h = sdFindHandle(request->handle);
    if (h == NULL) {
        return -3;
    }
    if (h->state == 0) {
        return -3;
    }
    if (request->volume >= 256 || request->fade >= 256) {
        return -9;
    }
    h->userVolume = (request->volume + 1) << 8;
    h->target = sndVolumeCurve[request->volume ^ 0xFF];
    h->fadeIndex = request->fade;
    return 0;
}
