/*
 * Memory: the vector helpers of this file, the arenas and the field's heap with
 * its record of what is allocated.
 */

#include "common.h"
#include "field_vec.h"
#include "field_msg.h"
#include "slots.h"
#include "field_heap.h"

/* what is never given back: 32-aligned, and as it comes */
extern FieldArena gFieldStaticArena[2];
extern void FieldFatalError(s32);

s32 FieldTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void FieldVecAdd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void FieldVecSub(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void FieldVecScale(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void FieldVecCopy(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* turns a vector a quarter of a turn about y */
void FieldVecTurnQuarter(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void FieldVecNormalize(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void FieldPointAdd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void FieldPointSub(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void FieldVecTurnQuarterDir(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void FieldVecScaleXYZ(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void FieldVecMidpoint(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void FieldVecAddXYZ(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void FieldVecSubXYZ(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void FieldVecMulXYZ(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void FieldVecScale3(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void FieldVecCopyXYZ(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* turns a vector a quarter of a turn about y */
void FieldVecTurnQuarterXZ(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void FieldVecNormalizeXYZ(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void FieldVecCross(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 FieldVecDot3(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void FieldVecSnapAxis(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

static inline u32 Align32(u32 at) {
    u32 up = at;

    if (at & 0x1F) {
        up = (at & ~0x1F) + 0x20;
    }
    return up;
}

/* the next `size` bytes of an arena, 32-aligned; NULL when it is full */
void *FieldArenaAlloc32(FieldArena *arena, s32 size) {
    u32 next = arena->next;
    u32 at = (next & 0x1F) ? (next & ~0x1F) + 0x20 : next;
    u32 result;

    next = at + size;
    result = next < arena->end;
    if (result) {
        arena->next = next;
        result = at;
    }
    return (void *) result;
}

/* the same, 4-aligned */
void *FieldArenaAlloc4(FieldArena *arena, s32 size) {
    u32 next = arena->next;
    u32 at = next;
    u32 result;

    at = (at & 3) ? (at & ~3) + 4 : at;
    next = at + size;
    result = next < arena->end;
    if (result) {
        arena->next = next;
        result = at;
    }
    return (void *) result;
}

u32 FieldArenaAlloc32Copy1(FieldArena *arena, s32 size) {
    u32 next = arena->next;
    u32 at = (next & 0x1F) ? (next & ~0x1F) + 0x20 : next;
    u32 result;

    next = at + size;
    result = next < arena->end;
    if (result) {
        arena->next = next;
        result = at;
    }
    return (void *) result;
}

u32 FieldArenaAlloc32Copy2(FieldArena *arena, s32 size) {
    u32 next = arena->next;
    u32 at = (next & 0x1F) ? (next & ~0x1F) + 0x20 : next;
    u32 result;

    next = at + size;
    result = next < arena->end;
    if (result) {
        arena->next = next;
        result = at;
    }
    return (void *) result;
}

u32 FieldArenaAlloc32Copy3(FieldArena *arena, s32 size) {
    u32 next = arena->next;
    u32 at = (next & 0x1F) ? (next & ~0x1F) + 0x20 : next;
    u32 result;

    next = at + size;
    result = next < arena->end;
    if (result) {
        arena->next = next;
        result = at;
    }
    return (void *) result;
}

void FieldStaticArenaInit(void) {
    u8 *block = FieldHeapAlloc(0x210000);
    u32 i;
    u32 count;

    gFieldStaticArena[0].base = block;
    gFieldStaticArena[0].next = block;
    block += 0x210000;
    count = 0x210000 / 16;
    /* what the loop did to each 16 bytes is gone */
    for (i = 0; i < count; i++) {
    }
    gFieldStaticArena[0].end = block;
}

/* the next `size` bytes for good, 32-aligned */
void *FieldStaticAlloc32(s32 size) {
    u32 from = gFieldStaticArena[0].next;

    from = (from & 0x1F) ? (from & ~0x1F) + 0x20 : from;
    gFieldStaticArena[0].next = from + size;
    return (void *) from;
}

/* the same, as it comes; the two count from places of their own */
void *FieldStaticAlloc(u32 size) {
    u32 old = gFieldStaticArena[1].next;

    gFieldStaticArena[1].next = old + size;
    return (void *) old;
}

/* syMalloc, with the block recorded */
void *FieldHeapAlloc(s32 size) {
    s32 n = gFieldHeapList.count;
    void *block = (*(void *(**)(s32)) memAllocSlot)(size);

    if (block == NULL) {
        FieldFatalError(0);
        return NULL;
    }
    gFieldHeapList.entries[n].block = block;
    gFieldHeapList.entries[n].size = size;
    gFieldHeapList.count++;
    gFieldHeapList.entries[n + 1].block = NULL;
    gFieldHeapList.entries[n + 1].size = 0;
    return block;
}

void FieldHeapFree(void *block) {
    s32 i;
    s32 j;
    s32 count;

    if (block == NULL) {
        return;
    }
    count = gFieldHeapList.count;
    i = count - 1;
    while (i >= 0) {
        if (gFieldHeapList.entries[i].block != block) {
            i--;
            continue;
        }
        memFree(block);
        for (j = i; j < count; j++) {
            gFieldHeapList.entries[j].block = gFieldHeapList.entries[j + 1].block;
            gFieldHeapList.entries[j].size = gFieldHeapList.entries[j + 1].size;
        }
        gFieldHeapList.count--;
        return;
    }
}

/* records a block allocated elsewhere */
void FieldHeapRecord(void *block) {
    gFieldHeapList.entries[gFieldHeapList.count].block = block;
    gFieldHeapList.entries[gFieldHeapList.count].size = 0;
    gFieldHeapList.count++;
}

void FieldHeapFreeAll(void) {
    s32 i;
    s32 free;
    s32 largest;

    for (i = gFieldHeapList.count - 1; i >= 0; i--) {
        if (gFieldHeapList.entries[i].block != NULL) {
            memFree(gFieldHeapList.entries[i].block);
            syMallocStat(&free, &largest);
        }
        gFieldHeapList.entries[i].block = NULL;
        gFieldHeapList.entries[i].size = 0;
    }
}

/* Zeroes `size` bytes, rounded down to whole words. */
void FieldClearWords(s32 *dst, u32 size) {
    s32 *end = (s32 *) ((u8 *) dst + (size >> 2 << 2));

    while (dst < end) {
        *dst++ = 0;
    }
}
