#include "common.h"

extern void njMultiMatrix(void *, s32);
extern void thMtxCopy(void *, void *);

void thMtxMultiplyTo(void *arg0, s32 arg1, void *arg2) {
    u8 sp[64];
    thMtxCopy(sp, arg2);
    njMultiMatrix(sp, arg1);
    thMtxCopy(arg0, sp);
}

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} P;
extern M *njCurrentMatrix;
extern void thVecCopy(s32, P *);

void thCalcPoint(M *m, P *in, s32 a) {
    P p;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    p.x = in->x * m->m[0][0] + in->y * m->m[1][0] + in->z * m->m[2][0] + m->m[3][0];
    p.y = in->x * m->m[0][1] + in->y * m->m[1][1] + in->z * m->m[2][1] + m->m[3][1];
    p.z = in->x * m->m[0][2] + in->y * m->m[1][2] + in->z * m->m[2][2] + m->m[3][2];
    thVecCopy(a, &p);
}

/* a motion: its data, and which kinds of key it has */
typedef struct {
    void *data;
    s32 unk4;
    u16 mask;
    u16 count;
} Motion;

s32 thMotionKeyIndex(Motion *s, s32 want) {
    s32 i;
    s32 n;
    u32 mask;
    s32 bit;

    if (s == 0) {
        return -1;
    }
    n = s->count & 0xF;
    mask = s->mask;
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
            if (want == bit) {
                return i;
            }
            mask &= ~bit;
        }
    }
    return -1;
}

typedef struct {
    void *keys[1];
    s32 count[1];
} Mk1;
typedef struct {
    void *keys[2];
    s32 count[2];
} Mk2;
typedef struct {
    void *keys[3];
    s32 count[3];
} Mk3;
typedef struct {
    void *keys[4];
    s32 count[4];
} Mk4;
typedef struct {
    void *keys[5];
    s32 count[5];
} Mk5;
typedef struct {
    u32 time;
    u8 pad[0xC];
} K16;
typedef struct {
    u32 time;
    u8 pad[0x10];
} K20;
typedef struct {
    u32 time;
    u8 pad[4];
} K8;
extern s32 njCnkMotionNode;
extern s32 thShapeNodeIndex;
extern void scePrintf(const char *, ...);
extern char D_003FD7B8[];
extern char D_003FD7F8[];
extern char D_003FD828[];

/* The keys on both sides of time t; after the last key comes the first. */
#define FIND_KEYS(K)                                                               \
    for (i = 0; i < count; i++) {                                                  \
        if (i != count - 1) {                                                      \
            if (((K *)keys)[i].time <= t && t < ((K *)keys)[i + 1].time) {         \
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

s32 __th_getkeypt_main(Motion *m, s32 type, f32 t, void **prev, void **next) {
    s32 count = 0;
    void *keys = 0;
    s32 node = njCnkMotionNode;
    s32 idx;
    s32 n;
    s32 i;

    if (m == 0) {
        return 0;
    }
    n = m->count & 0xF;
    idx = thMotionKeyIndex(m, type);
    if (type == 0x10 || type == 0x20) {
        node = thShapeNodeIndex;
    }
    if (idx < 0 || idx >= n) {
        return 0;
    }
    switch (n) {
        case 1: {
                Mk1 *p = m->data;
                keys = p[node].keys[idx];
                count = p[node].count[idx];
                break;
            }
        case 2: {
                Mk2 *p = m->data;
                keys = p[node].keys[idx];
                count = p[node].count[idx];
                break;
            }
        case 3: {
                Mk3 *p = m->data;
                keys = p[node].keys[idx];
                count = p[node].count[idx];
                break;
            }
        case 4: {
                Mk4 *p = m->data;
                keys = p[node].keys[idx];
                count = p[node].count[idx];
                break;
            }
        case 5: {
                Mk5 *p = m->data;
                keys = p[node].keys[idx];
                count = p[node].count[idx];
                break;
            }
    }
    if (keys != 0) {
        if (type == 1 || type == 4 || type == 8 || type == 0x40) {
            FIND_KEYS(K16);
        } else if (type == 0x2000) {
            FIND_KEYS(K20);
        } else if (type == 2) {
            FIND_KEYS(K16);
        } else if (type == 0x80 || type == 0x100) {
            FIND_KEYS(K8);
        } else if (type == 0x10 || type == 0x20) {
            if (count > 10000) {
                scePrintf(D_003FD7B8, count);
                scePrintf(D_003FD7F8, m, m->data, node, idx, m->unk4, m->mask, m->count, n);
                return 0;
            }
            FIND_KEYS(K8);
        } else {
            scePrintf(D_003FD828, type);
        }
    }
    return 0;
}
