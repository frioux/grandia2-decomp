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
extern s32 njCnkMotion;
extern s32 thMotionGetValue(s32, void *, s32);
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
