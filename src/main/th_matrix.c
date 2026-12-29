/* The renderer: matrices, motion nodes and quaternions. */
#include "common.h"
#include "th_render.h"

extern NJS_MOTION *njCnkMotion;
extern f32 njCnkMotionFrame;

extern void njUnitMatrix(f32 *);
extern void njMultiMatrix(f32 *, f32 *);
extern void njTranslate(f32 *, f32, f32, f32);
extern void njRotateX(f32 *, s32);
extern void njRotateY(f32 *, s32);
extern void njRotateZ(f32 *, s32);
extern void njScale(f32 *, f32, f32, f32);
extern f32 cosf(f32);
extern f32 sinf(f32);
extern s64 __extendsfdf2(f32);
extern s64 sqrt(s64);
extern f32 dptofp(s64);
extern s32 thMotionGetKeys(s32, void **, void **);
extern void scePrintf(const char *, ...);

s32 thMotionGetValue(s32 type, void *out, s32 frame);

/* a matrix that turns about one axis */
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

/* matching quirk: the disc converts the argument to double twice and drops the
 * first result; sqrt and the conversions are the soft double routines */
static __inline__ f32 softSqrtf(f32 v) {
    __extendsfdf2(v);
    return dptofp(sqrt(__extendsfdf2(v)));
}

/* the rotation matrix of a quaternion, normalised first */
void thMtxFromQuat(f32 *m, NJS_QUATERNION *q) {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
    f32 s;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    njUnitMatrix(m);
    w = q->re;
    x = q->im[0];
    y = q->im[1];
    z = q->im[2];
    s = 1.0f / softSqrtf(w * w + x * x + y * y + z * z);
    w *= s;
    x *= s;
    y *= s;
    z *= s;
    m[0] = 1.0f - 2.0f * (y * y + z * z);
    m[4] = 2.0f * x * y - 2.0f * z * w;
    m[5] = 1.0f - 2.0f * (x * x + z * z);
    m[1] = 2.0f * x * y + 2.0f * z * w;
    m[8] = 2.0f * x * z + 2.0f * y * w;
    m[2] = 2.0f * x * z - 2.0f * y * w;
    m[9] = 2.0f * y * z - 2.0f * x * w;
    m[6] = 2.0f * y * z + 2.0f * x * w;
    m[10] = 1.0f - 2.0f * (x * x + y * y);
}

/* turn a matrix by the three angles of a motion key */
void thMtxRotateXYZ(f32 *m, s32 ax, s32 ay, s32 az) {
    NJS_MATRIX rot[2]; /* matching quirk: the second is never used; the frame has its size */
    f32 sx = njSin(ax);
    f32 cx = njCos(ax);
    f32 sy = njSin(ay);
    f32 cy = njCos(ay);
    f32 sz = njSin(az);
    f32 cz = njCos(az);

    rot[0][15] = 1.0f;
    rot[0][3] = 0.0f;
    rot[0][7] = 0.0f;
    rot[0][11] = 0.0f;
    rot[0][12] = 0.0f;
    rot[0][13] = 0.0f;
    rot[0][14] = 0.0f;
    rot[0][10] = cx * cy;
    rot[0][1] = cy * sz;
    rot[0][2] = -sy;
    rot[0][6] = sx * cy;
    rot[0][0] = cy * cz;
    rot[0][4] = -(cx * sz) + sx * sy * cz;
    rot[0][5] = cx * cz + sx * sy * sz;
    rot[0][8] = sx * sz + cx * sy * cz;
    rot[0][9] = -(sx * cz) + cx * sy * sz;
    njMultiMatrix(m, rot[0]);
}

/* Move a matrix as the current motion moves a node: position, angle or
 * quaternion, scale. False when the node is not moved.
 * matching quirk: `frame` is passed on and never used; other files pass it */
s32 thMotionNodeMatrix(f32 *m, NJS_OBJECT *object, s32 frame) {
    f32 v[4];
    s32 ang[4];
    NJS_MATRIX rot;
    s32 evalflags = object->evalflags;

    if (njCnkMotion == 0 || (evalflags & NJD_EVAL_SKIP)) {
        return 0;
    }
    if (thMotionGetValue(NJD_MTYPE_POS_0, v, frame) != 0) {
        njTranslate(m, v[0], v[1], v[2]);
    } else {
        njTranslate(m, object->pos.x, object->pos.y, object->pos.z);
    }
    if (thMotionGetValue(NJD_MTYPE_QUAT_1, v, frame) != 0) {
        thMtxFromQuat(rot, (NJS_QUATERNION *)v);
        njMultiMatrix(m, rot);
    } else if (thMotionGetValue(NJD_MTYPE_ANG_1, ang, frame) != 0) {
        thMtxRotateXYZ(m, ang[0], ang[1], ang[2]);
    } else {
        njRotateX(m, object->ang[0]);
        njRotateY(m, object->ang[1]);
        njRotateZ(m, object->ang[2]);
    }
    if (thMotionGetValue(NJD_MTYPE_SCL_2, v, frame) != 0) {
        if (v[0] < -10000.0f) {
            v[0] = object->scl.x;
            v[1] = object->scl.y;
            v[2] = object->scl.z;
        }
        njScale(m, v[0], v[1], v[2]);
    } else {
        njScale(m, object->scl.x, object->scl.y, object->scl.z);
    }
    return 1;
}

/* The value of a motion's track at the current frame, between its two keys.
 * matching quirk: `frame` is unused; callers in other files pass it */
s32 thMotionGetValue(s32 type, void *out, s32 frame) {
    if (njCnkMotion == 0) {
        return 0;
    }
    if (njCnkMotionFrame >= njCnkMotion->nbFrame) {
        return 0;
    }
    if (type & (NJD_MTYPE_POS_0 | NJD_MTYPE_SCL_2 | NJD_MTYPE_VEC_3 | NJD_MTYPE_TARGET_3)) {
        NJS_MKEY_F *a, *b;
        f32 t;

        if (thMotionGetKeys(type, (void **)&a, (void **)&b) != 0) {
            t = (njCnkMotionFrame - a->keyframe) / ((f32)b->keyframe - a->keyframe);
            {
                s32 i;
                f32 *value = out;

                for (i = 0; i < 3; i++) {
                    value[i] = (1.0f - t) * a->key[i] + t * b->key[i];
                }
            }
        } else {
            return 0;
        }
    } else if (type & NJD_MTYPE_QUAT_1) {
        NJS_MKEY_QUAT *a, *b;
        f32 t;

        if (thMotionGetKeys(type, (void **)&a, (void **)&b) != 0) {
            t = (njCnkMotionFrame - a->keyframe) / ((f32)b->keyframe - a->keyframe);
            if (a->key[0] * b->key[0] + a->key[1] * b->key[1] + a->key[2] * b->key[2] + a->key[3] * b->key[3] >= 0.0f) {
                s32 i;
                f32 *value = out;

                for (i = 0; i < 4; i++) {
                    value[i] = (1.0f - t) * a->key[i] + t * b->key[i];
                }
            } else {
                s32 i;
                f32 *value = out;

                for (i = 0; i < 4; i++) {
                    value[i] = (1.0f - t) * a->key[i] - t * b->key[i];
                }
            }
        } else {
            return 0;
        }
    } else if (type & NJD_MTYPE_ANG_1) {
        NJS_MKEY_A *a, *b;
        f32 t;

        if (thMotionGetKeys(type, (void **)&a, (void **)&b) != 0) {
            t = (njCnkMotionFrame - a->keyframe) / ((f32)b->keyframe - a->keyframe);
            {
                s32 i;
                s32 *value = out;

                for (i = 0; i < 3; i++) {
                    value[i] = (1.0f - t) * a->key[i] + t * b->key[i];
                }
            }
        } else {
            return 0;
        }
    } else if (type & (NJD_MTYPE_ROLL_6 | NJD_MTYPE_ANGLE_7)) {
        NJS_MKEY_A1 *a, *b;
        f32 t;

        if (thMotionGetKeys(type, (void **)&a, (void **)&b) != 0) {
            t = (njCnkMotionFrame - a->keyframe) / ((f32)b->keyframe - a->keyframe);
            *(s32 *)out = (1.0f - t) * a->key + t * b->key;
        } else {
            return 0;
        }
    } else {
        scePrintf(STR_003FDCF8, type);
    }
    return 1;
}

void thVecCopy(NJS_VECTOR *dst, NJS_VECTOR *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void thMtxCopy(f32 *dst, f32 *src) {
    s32 i;

    for (i = 0; i < 16; i++) {
        *dst++ = *src++;
    }
}
