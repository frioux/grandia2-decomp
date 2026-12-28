#include "fs.h"
#include "sd.h"
/* G: 8 */

extern IopStatus *sndIopStatus;
extern s32 sdRelease(SdHandle *handle);

s32 func_0027A6A0(void) {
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
        status->result = sndIopStatus->sound[h->bank].state;
        break;
    }
    return 0;
}
