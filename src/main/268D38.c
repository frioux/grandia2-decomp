#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    s32 flags;
    s32 unk4;
    Vec pos;
    s32 ang[3];
    Vec scl;
} O;
typedef struct  {
    f32 m[4][4];
} M;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V4;
typedef struct {
    void *data;
    u32 frames;
} Motion;
extern Motion *njCnkMotion;
extern s32 thMotionGetValue(s32 type, void *out, s32 frame);
extern void njTranslate(M *, f32, f32, f32);
extern void thMtxFromQuat(M *, void *);
extern void njMultiMatrix(M *, M *);
extern void thMtxRotateXYZ(M *, s32, s32, s32);
extern void njRotateX(M *, s32);
extern void njRotateY(M *, s32);
extern void njRotateZ(M *, s32);
extern void njScale(M *, f32, f32, f32);

s32 thMotionNodeMatrix(M *m, O *o, s32 frame) {
    V4 v;
    V4 w;
    M rot;
    s32 flags = o->flags;

    if ((njCnkMotion == 0) || (flags & 0x40)) {
        return 0;
    }
    {
        if (thMotionGetValue(1, &v, frame) != 0) {
            njTranslate(m, v.x, v.y, v.z);
        } else {
            njTranslate(m, o->pos.x, o->pos.y, o->pos.z);
        }
        if (thMotionGetValue(0x2000, &v, frame) != 0) {
            thMtxFromQuat(&rot, &v);
            njMultiMatrix(m, &rot);
        } else if (thMotionGetValue(2, &w, frame) != 0) {
            thMtxRotateXYZ(m, *((s32 *) (&w.x)), *((s32 *) (&w.y)), *((s32 *) (&w.z)));
        } else {
            njRotateX(m, o->ang[0]);
            njRotateY(m, o->ang[1]);
            njRotateZ(m, o->ang[2]);
        }
        if (thMotionGetValue(4, &v, frame) != 0) {
            if (v.x < (-10000.0f)) {
                v.x = o->scl.x;
                v.y = o->scl.y;
                v.z = o->scl.z;
            }
            njScale(m, v.x, v.y, v.z);
        } else {
            njScale(m, o->scl.x, o->scl.y, o->scl.z);
        }
        return 1;
    }
}

typedef struct {
    u32 time;
    f32 v[4];
} KeyF;
typedef struct {
    u32 time;
    s32 v[3];
} KeyI;
extern s32 thMotionGetKeys(s32, void *, void *);
extern void scePrintf(const char *, ...);
extern char D_003FDCF8[];
extern f32 njCnkMotionFrame;

/* The value of a motion's track at the current frame, between its two keys. */
s32 thMotionGetValue(s32 type, void *out, s32 frame) {
    if (njCnkMotion == 0) {
        return 0;
    }
    if (njCnkMotionFrame >= njCnkMotion->frames) {
        return 0;
    }
    if (type & 0x4D) {
        KeyF *a, *b;
        f32 t;

        if (thMotionGetKeys(type, &a, &b) != 0) {
            t = (njCnkMotionFrame - a->time) / ((f32)b->time - a->time);
            {
                s32 i;
                f32 *value = out;

                for (i = 0; i < 3; i++) {
                    value[i] = (1.0f - t) * a->v[i] + t * b->v[i];
                }
            }
        } else {
            return 0;
        }
    } else if (type & 0x2000) {
        KeyF *a, *b;
        f32 t;

        if (thMotionGetKeys(type, &a, &b) != 0) {
            t = (njCnkMotionFrame - a->time) / ((f32)b->time - a->time);
            if (a->v[0] * b->v[0] + a->v[1] * b->v[1] + a->v[2] * b->v[2] + a->v[3] * b->v[3] >= 0.0f) {
                s32 i;
                f32 *value = out;

                for (i = 0; i < 4; i++) {
                    value[i] = (1.0f - t) * a->v[i] + t * b->v[i];
                }
            } else {
                {
                    s32 i;
                    f32 *value = out;

                    for (i = 0; i < 4; i++) {
                        value[i] = (1.0f - t) * a->v[i] - t * b->v[i];
                    }
                }
            }
        } else {
            return 0;
        }
    } else if (type & 2) {
        KeyI *a, *b;
        f32 t;

        if (thMotionGetKeys(type, &a, &b) != 0) {
            t = (njCnkMotionFrame - a->time) / ((f32)b->time - a->time);
            {
                s32 i;
                s32 *value = out;

                for (i = 0; i < 3; i++) {
                    value[i] = (1.0f - t) * a->v[i] + t * b->v[i];
                }
            }
        } else {
            return 0;
        }
    } else if (type & 0x180) {
        KeyI *a, *b;
        f32 t;

        if (thMotionGetKeys(type, &a, &b) != 0) {
            t = (njCnkMotionFrame - a->time) / ((f32)b->time - a->time);
        *(s32 *)out = (1.0f - t) * a->v[0] + t * b->v[0];
        } else {
            return 0;
        }
    } else {
        scePrintf(D_003FDCF8, type);
    }
    return 1;
}
