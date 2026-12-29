#include "common.h"
#include "sd.h"
/* G: 8 */

extern f32 sndDistanceScale;

s32 sdSetDistanceScale(f32 fparg0) {
    sndDistanceScale = fparg0;
    return 0;
}

typedef struct {
    s32 handle;
    u32 volume; /* 0..255 */
    u32 fade;   /* 0..255, index into the fade rate tables */
} SdVolumeRequest;

extern s32 sndVolumeCurve[256];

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
