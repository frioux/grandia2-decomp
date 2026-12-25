/* PARKED: 83.8%. Remaining: lb/lh for the sound table bank and volume bytes, register choice in the rate calculation, and the order of the stores around the key-on call. */
/* G: 8 */
#include "common.h"
#include "field_msg.h"

#undef sdGetStatus
#undef sdPlay
#undef sdStop

/* One of the sound driver's 64 handles (0x3F6F80). */
typedef struct {
    s32 handle;
    s8 state;      /* 0 free, 1 loading, 2 ready, 3 playing, -1 ended */
    s8 type;       /* sound type: 4 stream, 5 sample, 10 */
    u8 attr;       /* byte 1 of the sound table record */
    s8 sample;     /* sample: number in its bank; stream: start when ready */
    s16 voice;     /* sample: voice (-1 none) */
    s16 bank;      /* sample: bank; stream: stream channel */
    s16 volume;
    s16 unkE;
    s16 pan;
    s16 unk12;
    s16 left;
    s16 right;
    s32 base;      /* sample volume, 0..10000 */
    s32 fadeIndex;
    s32 sound;     /* sound number */
    s32 gain;      /* fade: current gain, 0..10000 */
    s32 target;    /* fade: gain to reach */
    s32 duration;  /* ticks after which the handle is freed; <= 0: none */
    s32 position;  /* ticks spent playing */
    s32 pitch;    /* sample: playback rate, 0x10000 = as recorded */
    s32 doppler;  /* rate change per step of distance volume */
    u8 unk3C[0x24];
    s32 core;      /* stream: channel + 2 */
    s32 userVolume; /* (volume + 1) << 8 */
} SdHandle;

/* One 8-byte record of the sound table, GR2.IDX. */
typedef struct {
    s8 type;   /* low 7 bits: 4 stream, 5 sample, 9 bank, 10; 0x80: loaded */
    u8 attr;
    s8 bank;   /* stream: channel (0 or 1); sample and bank: bank, low 4 bits */
    u8 sample; /* number in the bank */
    union {
        u32 key; /* stream: the key in STZ.IDX */
        struct {
            u16 duration; /* ticks */
            s16 volume;   /* 0..10000 */
        } s;
    } u;
} SdSound;

extern SdSound *D_004018E8; /* GR2.IDX */
extern SdHandle *sdFindHandle(s32 handle);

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

extern SdIopStatus *D_004017A0;
extern s32 D_003F4D00[24]; /* loudness of each voice */
extern s32 D_003F4D60[24];
extern s8 D_003F4DC0[24];
extern s32 D_003F4DD8[24];
extern SdHandle *D_003F4E38[24];
extern s32 func_00274FD0(s32, s32, s32, s32);
extern void func_0027A198(SdHandle *h);
extern s32 func_0027BC28(s32 loudness);
extern s32 func_0027BD40(SdHandle *h);
extern void func_0027BF98(s32 base, s32 gain, s32 volume, s32 pan, s32 *left, s32 *right);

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
    sound = &D_004018E8[request->sound];
    bank = sound->bank & 0xF;
    switch (h->state) {
    case 3:
        switch (h->type) {
        case 5:
            if (D_004017A0->bank[bank] == 0) {
                return -2;
            }
            if (request->volume >= 256) {
                if (func_0027BD40(h) < 0) {
                    return -2;
                }
                return -8;
            }
            {
                s16 v = sound->u.s.volume;
                base = v & 0x7FFF;
            }
            func_0027BF98(base < 10001 ? base : 10000, h->gain, request->volume, request->pan, &left, &right);
            pitch = h->volume - request->volume;
            pitch = h->doppler * pitch + 0x10000;
            if (pitch != h->pitch || h->left != left || h->right != right) {
                func_00274FD0(0x238, (h->voice << 24) | pitch, (bank << 16) | (s8)h->sample, (left << 16) | right);
                h->pitch = pitch;
                h->left = left;
                D_003F4D00[h->voice] = left + right;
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
            if (D_004017A0->bank[bank] != 2) {
                return -2;
            }
            if (request->volume >= 256) {
                return -8;
            }
            if (!(sound->type & 0x80)) {
                return -1;
            }
            if (h->state == 0) {
                h->target = 10000;
                h->doppler = 0x100;
                h->fadeIndex = 0;
                h->gain = 10000;
            }
            {
                s16 v = sound->u.s.volume;
                base = v & 0x7FFF;
            }
            if (base > 10000) {
                base = 10000;
            }
            func_0027BF98(base, h->gain, request->volume, request->pan, &left, &right);
            voice = func_0027BC28(left + right);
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
            if (func_00274FD0(0x210, voice, (bank << 16) | (s8)h->sample, (left << 16) | right) != 0) {
            h->left = left;
            h->position = 0;
            D_003F4E38[voice] = h;
            h->right = right;
            h->voice = voice;
            D_003F4D00[voice] = left + right;
            D_003F4DD8[voice] = h->type;
            h->duration = sound->u.s.duration;
            D_003F4D60[voice] = sound->u.s.duration;
            D_003F4DC0[voice] = 1;
            h->state = 3;
            } else {
                return -0xB;
            }
            break;
        case 4:
            if (h->state <= 0) {
                return -2;
            }
            h->sample = 1;
            h->handle = request->handle;
            h->position = 0;
            break;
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
