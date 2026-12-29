#include "common.h"
#include "slots.h"

u8 ChunkGetType(u8 *p) {
    return *(u8 *)(p + 0x0);
}

u32 ChunkGetFlags(u16 *arg0) {
    return (u16) *arg0 >> 8;
}

s32 *ChunkStripGetEntry(u16 *arg0, s16 arg1) {
    s32 stride = 0;

    if (*arg0 == 0x29) {
        stride = 6;
    }
    if (*arg0 == 0x2A) {
        stride = 7;
    }
    {
        s32 *p = (s32 *)(arg0 + 4);
        return p + stride * arg1;
    }
}

extern void VecAddClip(f32 *, f32 *, f32 *);
extern void VecSubClip(f32 *, f32 *, f32 *);
extern void VecScale3Clip(f32, f32 *);
extern void VecCopyClip(f32 *, f32 *);
extern f32 VecDotClip(f32 *, f32 *);

void SphereEncloseClip(f32 *center, f32 *radius, f32 *other, f32 size) {
    f32 diff[4];
    f32 len;
    f32 r;
    float new_var; /* matching quirk */
    f32 sum;
    r = *radius;
    if (size == 0.0f) {
        return;
    }
    VecSubClip(diff, center, other);
    len = sqrtf(VecDotClip(diff, diff));
    sum = len + r;
    if ((sum < size) || ((len + size) < r)) {
        if (sum < size) {
            VecCopyClip(center, other);
            *radius = size;
        }
        return;
    }
    sum = (sum + size) * 0.5f;
    *radius = sum;
    if (__builtin_fabsf(len) > 0.001f) {
        new_var = (sum - size) / len;
  do { } while (0); /* matching quirk */
        VecScale3Clip(new_var, diff);
        VecAddClip(center, other, diff);
    }
}
