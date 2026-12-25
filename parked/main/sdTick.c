/* PARKED: 75.6%. The disc also keeps 3 and 2 in saved registers (one more saved register); otherwise register choice and reload form of the state variable. */
/* G: 8 */
#include "common.h"
#include "sd.h"


extern SdSound *D_004018E8; /* GR2.IDX */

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
