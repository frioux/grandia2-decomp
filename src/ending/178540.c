#include "common.h"
#include "slots.h"

f32 InvSqrt(f32);

void VecSnapToAxisEnding(f32 *in, f32 *out) {
    /* matching quirk: a post-increment and then offsets from it */
    f32 x = *in++;
    f32 z = in[1];
    f32 y = *in;
    f32 length = x * x + z * z;
    f32 scale = InvSqrt(length);
    f32 angle;

    x *= scale;
    z *= scale;
    sqrtf(length);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0.0f;
        *out++ = y;
        *out = -1.0f;
    } else if (angle < 2.3561945f) {
        if (x < 0.0f) {
            *out = -1.0f;
        } else {
            *out = 1.0f;
        }
        out++;
        *out++ = y;
        *out = 0.0f;
    } else {
        *out++ = 0.0f;
        *out++ = y;
        *out = 1.0f;
    }
}

extern s32 D_0017FA00;
extern s32 gEndingResult;
extern volatile s32 gEndingVsyncCount;

void func_0017E078(void);
void EndingInit(void);
void EndingShutdown(void);
s32 EndingUpdate(void);

s32 EndingMain(void) {
    s32 done;

    func_0017E078();
    njSetBorderColor(0);
    EndingInit();
    D_0017FA00 = 0;
    do {
        gEndingVsyncCount = 0;
        done = EndingUpdate();
        if ((gEndingVsyncCount == 0) && (gEndingVsyncCount == 0)) {
            while (gEndingVsyncCount == 0) {
            }
        }
        vmsLcdUpdateBoot();
        njWaitVSync();
    } while (done == 0);
    EndingShutdown();
    return gEndingResult;
}
