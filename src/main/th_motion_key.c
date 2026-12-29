/* The renderer: motion keys and point transforms. */
#include "common.h"
#include "th_render.h"

/* find the pair of keys around frame `frame`; past the last, it and the first */
#define FIND_KEYS(K)                                                               \
    for (i = 0; i < count; i++) {                                                  \
        if (i != count - 1) {                                                      \
            if (((K *)keys)[i].keyframe <= frame && frame < ((K *)keys)[i + 1].keyframe) {         \
                *prev = &((K *)keys)[i];                                           \
                *next = &((K *)keys)[i + 1];                                       \
                return 1;                                                          \
            }                                                                      \
        } else {                                                                   \
            *prev = &((K *)keys)[i];                                               \
            *next = (K *)keys;                                                     \
            return 1;                                                              \
        }                                                                          \
    }                                                                              \
    return 0

/* per node, for each of n elements: its keys and their number */
typedef struct {
    void *p[1];
    s32 nb[1];
} NJS_MDATA1;

typedef struct {
    void *p[2];
    s32 nb[2];
} NJS_MDATA2;

typedef struct {
    void *p[3];
    s32 nb[3];
} NJS_MDATA3;

typedef struct {
    void *p[4];
    s32 nb[4];
} NJS_MDATA4;

typedef struct {
    void *p[5];
    s32 nb[5];
} NJS_MDATA5;

extern NJS_MOTION *njCnkMotion;
extern f32 njCnkMotionFrame;
extern s32 njCnkMotionNode;
extern s32 thShapeNodeIndex;

extern void njMultiMatrix(f32 *, f32 *);
extern void thMtxCopy(f32 *, f32 *);
extern void thVecCopy(NJS_VECTOR *, NJS_VECTOR *);
extern void __th_MakePolygonPacket(void *, void *, s32, s32, u32);
extern void movDrawPicture(void);
extern void scePrintf(const char *, ...);

/* dst = a * b, through a copy, so that dst may be either */
void thMtxMultiplyTo(f32 *dst, f32 *b, f32 *a) {
    NJS_MATRIX m;

    thMtxCopy(m, a);
    njMultiMatrix(m, b);
    thMtxCopy(dst, m);
}

/* transform a point by a matrix */
void thCalcPoint(f32 *m, NJS_VECTOR *in, NJS_VECTOR *out) {
    NJS_VECTOR p;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    p.x = in->x * m[0] + in->y * m[4] + in->z * m[8] + m[12];
    p.y = in->x * m[1] + in->y * m[5] + in->z * m[9] + m[13];
    p.z = in->x * m[2] + in->y * m[6] + in->z * m[10] + m[14];
    thVecCopy(out, &p);
}

/* which of a motion's elements is of type `type`, or -1 */
s32 thMotionKeyIndex(NJS_MOTION *motion, s32 type) {
    s32 i;
    s32 n;
    u32 mask;
    s32 bit;

    if (motion == 0) {
        return -1;
    }
    n = motion->inp_fn & 0xF;
    mask = motion->type;
    for (i = 0; i < n; i++) {
        bit = 0;
        if (mask & 1) {
            bit = 1;
        } else if (mask & 0x2002) {
            bit = (mask & 2) ? 2 : 0x2000;
        } else if (mask & 4) {
            bit = 4;
        } else if (mask & 0x48) {
            bit = (mask & 8) ? 8 : 0x40;
        } else if (mask & 0x10) {
            bit = 0x10;
        } else if (mask & 0x20) {
            bit = 0x20;
        } else if (mask & 0x80) {
            bit = 0x80;
        } else if (mask & 0x100) {
            bit = 0x100;
        } else if (mask & 0x200) {
            bit = 0x200;
        } else if (mask & 0x400) {
            bit = 0x400;
        } else if (mask & 0x1800) {
            bit = (mask & 0x800) ? 0x800 : 0x1000;
        }
        if (bit != 0) {
            if (type == bit) {
                return i;
            }
            mask &= ~bit;
        }
    }
    return -1;
}

/* the keys of one element of the current node around a frame */
s32 __th_getkeypt_main(NJS_MOTION *motion, s32 type, f32 frame, void **prev, void **next) {
    s32 count = 0;
    void *keys = 0;
    s32 node = njCnkMotionNode;
    s32 idx;
    s32 n;
    s32 i;

    if (motion == 0) {
        return 0;
    }
    n = motion->inp_fn & 0xF;
    idx = thMotionKeyIndex(motion, type);
    if (type == NJD_MTYPE_VERT_4 || type == NJD_MTYPE_NORM_5) {
        node = thShapeNodeIndex;
    }
    if (idx < 0 || idx >= n) {
        return 0;
    }
    switch (n) {
        case 1: {
                NJS_MDATA1 *p = motion->mdata;
                keys = p[node].p[idx];
                count = p[node].nb[idx];
                break;
            }
        case 2: {
                NJS_MDATA2 *p = motion->mdata;
                keys = p[node].p[idx];
                count = p[node].nb[idx];
                break;
            }
        case 3: {
                NJS_MDATA3 *p = motion->mdata;
                keys = p[node].p[idx];
                count = p[node].nb[idx];
                break;
            }
        case 4: {
                NJS_MDATA4 *p = motion->mdata;
                keys = p[node].p[idx];
                count = p[node].nb[idx];
                break;
            }
        case 5: {
                NJS_MDATA5 *p = motion->mdata;
                keys = p[node].p[idx];
                count = p[node].nb[idx];
                break;
            }
    }
    if (keys != 0) {
        if (type == NJD_MTYPE_POS_0 || type == NJD_MTYPE_SCL_2 || type == NJD_MTYPE_VEC_3 ||
            type == NJD_MTYPE_TARGET_3) {
            FIND_KEYS(NJS_MKEY_F);
        } else if (type == NJD_MTYPE_QUAT_1) {
            FIND_KEYS(NJS_MKEY_QUAT);
        } else if (type == NJD_MTYPE_ANG_1) {
            FIND_KEYS(NJS_MKEY_A);
        } else if (type == NJD_MTYPE_ROLL_6 || type == NJD_MTYPE_ANGLE_7) {
            FIND_KEYS(NJS_MKEY_A1);
        } else if (type == NJD_MTYPE_VERT_4 || type == NJD_MTYPE_NORM_5) {
            if (count > 10000) {
                scePrintf(STR_003FD7B8, count);
                scePrintf(STR_003FD7F8, motion, motion->mdata, node, idx, motion->nbFrame, motion->type,
                          motion->inp_fn, n);
                return 0;
            }
            FIND_KEYS(NJS_MKEY_P);
        } else {
            scePrintf(STR_003FD828, type);
        }
    }
    return 0;
}

/* the same for the current motion and frame */
s32 thMotionGetKeys(s32 type, void **prev, void **next) {
    return __th_getkeypt_main(njCnkMotion, type, njCnkMotionFrame, prev, next);
}

/* draw one queued polygon entry */
void thPolygonEntryDraw(ThPolygonEntry *entry) {
    if (!(entry->flags & 0x8000)) {
        __th_MakePolygonPacket(entry->texture, entry->vertices, entry->count, entry->flags, entry->clut);
        entry->vertices = 0;
    } else {
        movDrawPicture();
        entry->vertices = 0;
    }
}
