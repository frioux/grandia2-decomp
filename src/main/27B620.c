#include "common.h"
/* G: 8 */

extern s32 D_004018E0;
extern void iopUpdate();
extern void func_00279E00();
extern void func_0027B068();

s32 sdLoading(void) {
    return D_004018E0;
}

void sdFlush(void) {
    if (D_004018E0 != 0) {
        do {
            iopUpdate();
            func_0027B068();
            func_00279E00();
        } while (D_004018E0 != 0);
    }
}

/* G: 8 */
#include "sd.h"

extern SdSound *sdSoundTable; /* GR2.IDX */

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

extern SdStreamChannel sndStrmSlots[];
extern s32 D_003F4400[];  /* fade step by rate */
extern s32 D_003F4800[];  /* fade factor by rate */
extern s32 sndSeVoiceTimer[24];
extern s8 sndSeVoiceState[24];
extern SdHandle sdHandles[64];
extern SdIopStatus *sndIopStatus;
extern s8 sndPaused;     /* paused */
extern s32 D_004018AC;    /* driver running */
extern s32 iopCommand(s32, s32, s32, s32);
extern void func_0027B068(void);
extern s32 sdRelease(SdHandle *h);
extern s32 sdSendVolume(SdHandle *h, s32 gain);

/* The driver's tick, once a vertical blank. */

void sdTick(void) {
    SdHandle *h;
    u8 state;
    s32 gain;
    s32 i;

    h = sdHandles;
    if (D_004018AC == 0) {
        return;
    }
    func_0027B068();
    if (sndPaused != 0) {
        return;
    }
    for (i = 0; i < 64; i++, h++) {
        if (h->state == 3) {
            h->position++;
            if (h->duration > 0 && h->position >= h->duration) {
                sdRelease(h);
            }
        }
        if (h->type == 4 && h->state > 0) {
            switch (h->state) {
            case 1:
                if ((u32)(sndIopStatus->entry[h->bank].state - 3) < 3) {
                    h->state = 2;
                }
                break;
            case 2:
                if (h->voice == 0) {
                    h->voice = 1;
                    h->duration = sndIopStatus->entry[h->bank].duration;
                }
                if (h->sample != 0) {
                    if (iopCommand(0x218, h->bank, 0, 0) != 0) {
                        h->sample = 2;
                        h->state = 3;
                    }
                }
                break;
            default:
                if ((s8)sndIopStatus->entry[h->bank].state == 0xB) {
                    h->state = -1;
                    sndStrmSlots[h->bank + 2].open = 0;
                }
                break;
            }
        }
        if (h->state != 0) {
            gain = h->gain;
            if (gain < h->target) {
                gain += D_003F4400[h->fadeIndex];
                gain += D_003F4400[h->fadeIndex];
                if (gain > h->target) {
                    gain = h->target;
                }
                if (sdSendVolume(h, gain) != 0) {
                    h->gain = gain;
                }
            }
            if (h->gain > h->target) {
                gain = gain * D_003F4800[h->fadeIndex] / 10000 * D_003F4800[h->fadeIndex] / 10000;
                if (gain < h->target) {
                    gain = h->target;
                }
                if (sdSendVolume(h, gain) != 0) {
                    h->gain = gain;
                }
            }
        }
    }
    for (i = 0; i < 24; i++) {
        s32 *hold = sndSeVoiceState + i;
        s32 *timer = sndSeVoiceTimer + i;
        if (sndSeVoiceState[i] < 0) {
            sndSeVoiceState[i]++;
        }
        if (*timer > 0) {
            (*timer)--;
            if (sndSeVoiceState[i] > 0 && *timer == 0) {
                if (iopCommand(0x220, i, 0, 0) != 0) {
                    sndSeVoiceState[i] = -10;
                } else {
                    *timer = 1;
                }
            }
        }
    }
}
