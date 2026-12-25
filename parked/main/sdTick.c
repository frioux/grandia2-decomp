/* PARKED: 75.6%. The disc also keeps 3 and 2 in saved registers (one more saved register); otherwise register choice and reload form of the state variable. */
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

/* The IOP's state as copied to the EE, 8 bytes per stream channel or bank. */
typedef struct {
    u8 state;
    u8 pad1[3];
    s32 duration;
} SdIopEntry;

typedef struct {
    u8 pad0[0x40];
    SdIopEntry entry[1];
} SdIopStatus;

typedef struct {
    s16 open;
    u8 pad[14];
} SdStreamChannel;

extern SdStreamChannel D_003F2BD0[];
extern s32 D_003F4400[];  /* fade step by rate */
extern s32 D_003F4800[];  /* fade factor by rate */
extern s32 D_003F4D60[24];
extern s8 D_003F4DC0[24];
extern SdHandle D_003F6F80[64];
extern SdIopStatus *D_004017A0;
extern s8 D_004018A9;     /* paused */
extern s32 D_004018AC;    /* driver running */
extern s32 func_00274FD0(s32, s32, s32, s32);
extern void func_0027B068(void);
extern s32 func_0027BD40(SdHandle *h);
extern s32 func_0027BED0(SdHandle *h, s32 gain);

/* The driver's tick, once a vertical blank. */
void func_0027B668(void) {
    SdHandle *h;
    u8 state;
    s32 gain;
    s32 i;

    h = D_003F6F80;
    if (D_004018AC == 0) {
        return;
    }
    func_0027B068();
    if (D_004018A9 != 0) {
        return;
    }
    for (i = 63; i >= 0; i--, h++) {
        state = h->state;
        if ((s8)state == 3) {
            h->position++;
            if (h->duration > 0 && h->position >= h->duration) {
                func_0027BD40(h);
                state = h->state;
            }
        }
        if (h->type == 4 && (s8)state > 0) {
            switch ((s8)state) {
            default:
                if ((s8)D_004017A0->entry[h->bank].state == 0xB) {
                    h->state = -1;
                    state = -1;
                    D_003F2BD0[h->bank + 2].open = 0;
                }
                break;
            case 1:
                if ((u32)(D_004017A0->entry[h->bank].state - 3) < 3) {
                    h->state = 2;
                    state = 2;
                }
                break;
            case 2:
                if (h->voice == 0) {
                    h->voice = 1;
                    h->duration = D_004017A0->entry[h->bank].duration;
                }
                if (h->sample != 0) {
                    if (func_00274FD0(0x218, h->bank, 0, 0) != 0) {
                        state = 3;
                        h->sample = 2;
                        h->state = 3;
                    } else {
                        state = h->state;
                    }
                }
                break;
            }
        }
        if ((s8)state != 0) {
            gain = h->gain;
            if (gain < h->target) {
                gain += D_003F4400[h->fadeIndex];
                gain += D_003F4400[h->fadeIndex];
                if (gain > h->target) {
                    gain = h->target;
                }
                if (func_0027BED0(h, gain) != 0) {
                    h->gain = gain;
                } else {
                    gain = h->gain;
                }
            }
            if (h->target < gain) {
                gain = gain * D_003F4800[h->fadeIndex] / 10000 * D_003F4800[h->fadeIndex] / 10000;
                if (gain < h->target) {
                    gain = h->target;
                }
                if (func_0027BED0(h, gain) != 0) {
                    h->gain = gain;
                }
            }
        }
    }
    for (i = 0; i < 24; i++) {
        if (D_003F4DC0[i] < 0) {
            D_003F4DC0[i]++;
        }
        if (D_003F4D60[i] > 0) {
            D_003F4D60[i]--;
            if (D_003F4DC0[i] > 0 && D_003F4D60[i] == 0) {
                if (func_00274FD0(0x220, i, 0, 0) != 0) {
                    D_003F4DC0[i] = -10;
                } else {
                    D_003F4D60[i] = 1;
                }
            }
        }
    }
}
