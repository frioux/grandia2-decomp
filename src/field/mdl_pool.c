/*
 * The model pool: its vector helpers, the choice of pool, allocating from it
 * and laying it out.
 */

#include "common.h"
#include "field_parts.h"
#include "field_mdlpool.h"
#include "field_msg.h"
#include "slots.h"

extern void FieldFatalError(s32);
extern s32 ChrModelCountParts(void *);

s32 MdlPoolTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirMdlPool(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirMdlPool(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirMdlPool(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirMdlPool(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirMdlPool(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirMdlPool(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointMdlPool(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointMdlPool(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWMdlPool(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleMdlPool(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidMdlPool(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddMdlPool(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubMdlPool(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulMdlPool(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3MdlPool(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyMdlPool(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterMdlPool(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeMdlPool(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossMdlPool(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotMdlPool(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisMdlPool(f32 *in, f32 *out) {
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

void MdlPoolSelect(MdlPool *pool) {
    gMdlPool = pool;
}

/* takes the next free node; 0xA and 0xB are the errors for a full list */
void *MdlPoolAllocPart(void) {
    PoolNodeList *list = gMdlPool->nodes;
    s32 index = list->count;
    s32 next = index + 1;

    if (gMdlPool->nodeCapacity < next) {
        FieldFatalError(0xA);
    }
    list->count = next;
    return &list->entries[index];
}

void *MdlPoolAllocModel(void) {
    PoolChrList *list = gMdlPool->chrs;
    s32 index = list->count;
    s32 next = index + 1;

    if (gMdlPool->chrCapacity < next) {
        FieldFatalError(0xB);
    }
    list->count = next;
    return &list->entries[index];
}

static inline u32 Align32(u32 n) {
    return (n & 0x1F) ? (n & ~0x1F) + 0x20 : n;
}

/* Lays the pool's lists out from p, by its capacities, and returns the end. */
u32 *MdlPoolLayout(u32 *p) {
    MdlPool *pool = gMdlPool;
    u32 n;

    *p = 0;
    pool->models = (PoolModelList *) p;
    n = pool->modelCapacity * 0x1C + 4;
    p += Align32(n) >> 2;
    *p = 0;
    pool->chrs = (PoolChrList *) p;
    n = (pool->chrCapacity << 7) + 4;
    p += Align32(n) >> 2;
    *p = 0;
    pool->nodes = (PoolNodeList *) p;
    n = pool->nodeCapacity * 0x44 + 4;
    p += Align32(n) >> 2;
    pool->wordStart = (u8 *) p;
    pool->wordTop = (u8 *) p;
    n = pool->wordCapacity * 4;
    p += Align32(n) >> 2;
    pool->wordEnd = (u8 *) p;
    pool->qwordStart = (u8 *) p;
    pool->qwordTop = (u8 *) p;
    n = pool->qwordCapacity * 0x10;
    p += Align32(n) >> 2;
    gMdlPool->qwordEnd = (u8 *) p;
    pool->tex.start = (u8 *) p;
    pool->tex.top = (u8 *) p;
    n = pool->texSlotCapacity * 0xC;
    p += Align32(n) >> 2;
    pool->tex.end = (u8 *) p;
    return p;
}
