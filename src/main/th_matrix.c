/* The renderer: matrices, motion nodes and quaternions. */
#include "common.h"
#include "ninja.h"

typedef struct {
    f32 m[4][4];
} M;

typedef struct {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} Quat;

typedef struct {
    f32 m[16];
} Matrix;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s32 flags;
    s32 unk4;
    Vec pos;
    s32 ang[3];
    Vec scl;
} O;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V4;

typedef struct {
    void *data;
    u32 frames;
} Motion;

typedef struct {
    u32 time;
    f32 v[4];
} KeyF;

typedef struct {
    u32 time;
    s32 v[3];
} KeyI;

extern void njUnitMatrix(f32 *);
extern f32 cosf(f32);
extern f32 sinf(f32);
extern s64 __extendsfdf2(f32);
extern s64 sqrt(s64);
extern f32 dptofp(s64);
extern void njMultiMatrix();
extern Motion *njCnkMotion;
extern void njTranslate(M *, f32, f32, f32);
extern void njRotateX(M *, s32);
extern void njRotateY(M *, s32);
extern void njRotateZ(M *, s32);
extern void njScale(M *, f32, f32, f32);
extern s32 thMotionGetKeys(s32, void *, void *);
extern void scePrintf(const char *, ...);
extern char D_003FDCF8[];
extern f32 njCnkMotionFrame;

s32 thMotionGetValue(s32 type, void *out, s32 frame);

void thMtxMakeRotX(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    njUnitMatrix(m);
    m[5] = cosf(a);
    m[9] = -sinf(a);
    m[6] = sinf(a);
    m[10] = cosf(a);
}

void thMtxMakeRotY(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    njUnitMatrix(m);
    m[0] = cosf(a);
    m[8] = sinf(a);
    m[2] = -sinf(a);
    m[10] = cosf(a);
}

void thMtxMakeRotZ(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    njUnitMatrix(m);
    m[0] = cosf(a);
    m[4] = -sinf(a);
    m[1] = sinf(a);
    m[5] = cosf(a);
}

static __inline__ f32 sqrtf_(f32 v) { __extendsfdf2(v); return dptofp(sqrt(__extendsfdf2(v))); }

void thMtxFromQuat(M *m, Quat *q) {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    if (m == 0) {
        m = njCurrentMatrix;
    }
    njUnitMatrix((f32 *)m);
    w = q->w;
    x = q->x;
    y = q->y;
    z = q->z;
    s = 1.0f / sqrtf_(w * w + x * x + y * y + z * z);
    w *= s;
    x *= s;
    y *= s;
    z *= s;
    m->m[0][0] = 1.0f - 2.0f * (y * y + z * z);
    m->m[1][0] = 2.0f * x * y - 2.0f * z * w;
    m->m[1][1] = 1.0f - 2.0f * (x * x + z * z);
    m->m[0][1] = 2.0f * x * y + 2.0f * z * w;
    m->m[2][0] = 2.0f * x * z + 2.0f * y * w;
    m->m[0][2] = 2.0f * x * z - 2.0f * y * w;
    m->m[2][1] = 2.0f * y * z - 2.0f * x * w;
    m->m[1][2] = 2.0f * y * z + 2.0f * x * w;
    m->m[2][2] = 1.0f - 2.0f * (x * x + y * y);
}

/* turn a matrix by the three angles of a motion key */
void thMtxRotateXYZ(f32 *m, s32 ax, s32 ay, s32 az) {
    Matrix rot[2]; /* the second is never used; it gives the frame its size */
    f32 sx = njSin(ax);
    f32 cx = njCos(ax);
    f32 sy = njSin(ay);
    f32 cy = njCos(ay);
    f32 sz = njSin(az);
    f32 cz = njCos(az);

    rot[0].m[15] = 1.0f;
    rot[0].m[3] = 0.0f;
    rot[0].m[7] = 0.0f;
    rot[0].m[11] = 0.0f;
    rot[0].m[12] = 0.0f;
    rot[0].m[13] = 0.0f;
    rot[0].m[14] = 0.0f;
    rot[0].m[10] = cx * cy;
    rot[0].m[1] = cy * sz;
    rot[0].m[2] = -sy;
    rot[0].m[6] = sx * cy;
    rot[0].m[0] = cy * cz;
    rot[0].m[4] = -(cx * sz) + sx * sy * cz;
    rot[0].m[5] = cx * cz + sx * sy * sz;
    rot[0].m[8] = sx * sz + cx * sy * cz;
    rot[0].m[9] = -(sx * cz) + cx * sy * sz;
    njMultiMatrix(m, &rot[0]);
}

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

void thVecCopy(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0) = (f32) *(f32 *)((u8 *)(arg1) + 0);
    *(f32 *)((u8 *)(arg0) + 4) = (f32) *(f32 *)((u8 *)(arg1) + 4);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg1) + 8);
}

void thMtxCopy(f32 *arg0, f32 *arg1) {
    f32 *var_a0;
    f32 *var_a1;
    f32 temp_f0;
    s32 var_v0;

    var_a0 = arg0;
    var_a1 = arg1;
    var_v0 = 0xF;
    do {
        temp_f0 = *var_a1;
        var_v0 -= 1;
        var_a1 += 1;
        *var_a0 = temp_f0;
        var_a0 += 1;
    } while (var_v0 >= 0);
}
