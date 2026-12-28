#include "common.h"
#include "sd.h"

s32 func_0027A960(void) {
    return 0;
}

typedef struct {
    s32 handle;
    u32 volume;
    u32 time;
} SdVolumeRequest;

s32 SndCheckFadeParams(SdVolumeRequest *request) {
    if (request->volume >= 256) {
        return -9;
    }
    if (request->time >= 256) {
        return -9;
    }
    return 0;
}

extern s32 sndVolumeCurve[256];
extern s32 iopCommand(s32, s32, s32, s32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} SdControlRequest;

s32 sdControl(s32 command, SdControlRequest *request) {
    SdHandle *h;
    s32 i;

    switch (command) {
    case 1:
        h = sdFindHandle(request->unk0);
        if (h->state != 0) {
            h->doppler = request->unk4;
        }
        break;
    case 0x10:
        if (iopCommand(0x260, request->unk0, request->unk4, request->unk8) == 0) {
            return -0xB;
        }
        break;
    case 0x100:
        if (iopCommand(0x250, request->unk0, 0, 0) == 0) {
            return -0xB;
        }
        for (i = 0; i < 64; i++) {
            h = sdFindHandle(i);
            if (h != NULL && h->type == 4 && h->state != 0) {
                iopCommand(0x234, h->bank, sndVolumeCurve[((h->userVolume >> 8) - 1) ^ 0xFF], 0);
                break;
            }
        }
        break;
    }
    return 0;
}
