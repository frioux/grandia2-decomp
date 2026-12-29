/* G: 8 */
#include "common.h"
#include "sd.h"


extern SdSound *sdSoundTable; /* GR2.IDX */

typedef struct {
    s32 handle; /* 9: restart the handle first */
    s32 sound;
    s32 volume; /* 0..255; samples: 0 is loudest */
    s32 pan;
} SdPlayRequest;

typedef struct {
    u8 pad0[0x30];
    s8 bank[16]; /* 2: loaded */
} SdIopStatus;

extern SdIopStatus *sndIopStatus;
extern s32 sndSeVoiceVol[24]; /* loudness of each voice */
extern s32 sndSeVoiceTimer[24];
extern s8 sndSeVoiceState[24];
extern s32 sndSeVoiceType[24];
extern SdHandle *sndSeVoiceHandle[24];
extern s32 iopCommand(s32, s32, s32, s32);
extern s32 sdAllocVoice(s32 loudness);
extern s32 sdRelease(SdHandle *h);
extern void sdPanVolume(s32 base, s32 gain, s32 volume, s32 pan, s32 *left, s32 *right);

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
            if (sndIopStatus->bank[bank] == 0) {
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
            if (sndIopStatus->bank[bank] != 2) {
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
