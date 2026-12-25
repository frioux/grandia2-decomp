/* PARKED: 96.7%. Only the placement of li v0,-9 differs (disc: in the delay slot of the NULL test). */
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

/* The IOP's state as copied to the EE, 8 bytes per stream channel. */
typedef struct {
    u8 state;
    u8 pad1[7];
} SdIopEntry;

typedef struct {
    u8 pad0[0x40];
    SdIopEntry entry[1];
} SdIopStatus;

extern SdIopStatus *D_004017A0;
extern SdHandle *sdFindHandle(s32 handle);

s32 sdGetStatus(s32 handle, SdStatus *status) {
    SdHandle *h;
    s32 result = -9;

    if (status != NULL) {
        status->state = 0;
        status->unk2 = 0;
        status->unk8 = 0;
        status->unk4 = 0;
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
        status->unk2 = h->attr;
        status->type = h->type;
        status->unk8 = h->userVolume;
        status->unk4 = h->userVolume;
        switch (h->type) {
        case 5:
        case 10:
            status->result = h->voice;
            break;
        case 4:
            status->result = D_004017A0->entry[h->bank].state;
            break;
        }
        result = 0;
    }
    return result;
}
