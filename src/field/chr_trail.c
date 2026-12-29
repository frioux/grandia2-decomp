/* The trail of places the leader has been, which the others follow. */
#include "common.h"
#include "field_vec.h"
#include "field_trail.h"
#include "field_party.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x44];
    ChrTrail *trail;
} PartyState;

extern PartyState *PartyGetState(void);

/* This file's copy of the type size and vector helpers. */
s32 TrailTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirTrail(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirTrail(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirTrail(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirTrail(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirTrail(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}

void VecNormalizeDirTrail(void *arg0) {
    f32 temp_f0;
    temp_f0 = InvSqrt(VuVecDot(arg0, arg0));
    *((f32 *) (((u8 *) arg0) + 0)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0))) * temp_f0);
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) ((*((f32 *) (((u8 *) arg0) + 4))) * temp_f0);
    *((f32 *) (((u8 *) arg0) + 8)) = (f32) ((*((f32 *) (((u8 *) arg0) + 8))) * temp_f0);
}

void VecAddPointTrail(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointTrail(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWTrail(void *arg0) {
    f32 temp_f1;
    temp_f1 = (f32) (s32) (*(f32 *)((u8 *)(arg0) + 0));
    (*(f32 *)((u8 *)(arg0) + 0)) = (f32) -(*(f32 *)((u8 *)(arg0) + 0xC));
    (*(f32 *)((u8 *)(arg0) + 0xC)) = temp_f1;
}

void VecScaleTrail(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidTrail(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddTrail(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubTrail(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulTrail(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Trail(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyTrail(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterTrail(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}

void VecNormalizeTrail(void *arg0) {
    f32 temp_f0;
    temp_f0 = InvSqrt(VuVecDot(arg0, arg0));
    *((f32 *) (((u8 *) arg0) + 0)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0))) * temp_f0);
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) ((*((f32 *) (((u8 *) arg0) + 4))) * temp_f0);
    *((f32 *) (((u8 *) arg0) + 8)) = (f32) ((*((f32 *) (((u8 *) arg0) + 8))) * temp_f0);
}

void VecCrossTrail(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotTrail(void *arg0, void *arg1) {
    return (*(f32 *)((u8 *)(arg0) + 0) * *(f32 *)((u8 *)(arg1) + 0)) + (*(f32 *)((u8 *)(arg0) + 4) * *(f32 *)((u8 *)(arg1) + 4)) + (*(f32 *)((u8 *)(arg0) + 8) * *(f32 *)((u8 *)(arg1) + 8));
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisTrail(f32 *in, f32 *out) {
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

/* clears a trail of `count` points (it keeps one fewer) */
void ChrTrailReset(ChrTrail *trail, s32 count) {
    TrailPoint *point;
    s32 i;

    for (i = 0; i < count; i++) {
        point = &trail->points[i];
        point->pos.x = 0.0f;
        point->pos.y = 0.0f;
        point->pos.z = 0.0f;
        point->floor = 0;
        point->length = 0.0f;
    }
    trail->count = count - 1;
    trail->head = 0;
}

/* the point `back` places from the head of the ring */
TrailPoint *ChrTrailGet(ChrTrail *trail, s32 back) {
    u32 i = trail->head + back;

    if (i >= trail->count) {
        return &trail->points[i - trail->count];
    }
    return &trail->points[i];
}

/* the length of the trail between two places counted from its head */
f32 ChrTrailSumDist(ChrTrail *trail, s32 from, s32 to) {
    s32 i = from;
    s32 end;
    f32 sum;

    if (i == to) {
        return 0.0f;
    }
    i += trail->head;
    to += trail->head;
    i %= trail->count;
    end = to % trail->count;
    sum = 0.0f;
    if (end < i) {
        for (; i < trail->count; i++) {
            sum += ((f32 *)trail)[i * 5 + 6]; /* points[i].length */
        }
        i = 0;
    }
    for (; i < end; i++) {
        sum += ((f32 *)trail)[i * 5 + 6]; /* points[i].length */
    }
    return sum;
}

/* adds a place at the head, with how far it is from the last */
void ChrTrailPush(ChrTrail *trail, TrailPos *pos, s32 floor) {
    s32 next = trail->head;
    s32 head = next;
    TrailPoint *e;
    f32 px;
    f32 pz;

    next--;
    if (next < 0) {
        next = trail->count - 1;
    }
    e = &trail->points[head];
    /* volatile to keep the disc's order of the two loads */
    pz = *(volatile f32 *)&e->pos.z;
    px = *(volatile f32 *)&e->pos.x;
    e = &trail->points[next];
    e->pos.x = pos->x;
    e->floor = floor;
    do {
        e->pos.y = pos->y;
        e->pos.z = pos->z;
        e->length = sqrtf((px - pos->x) * (px - pos->x) + (pz - pos->z) * (pz - pos->z));
        trail->head = next;
    } while (0);
}

/* makes the whole trail the one place */
void ChrTrailFill(ChrTrail *trail, TrailPos *pos, s32 floor) {
    TrailPoint *e = trail->points;
    u32 i;

    for (i = 0; i < trail->count; i++) {
        e->floor = floor;
        e->pos.x = pos->x;
        e->pos.y = pos->y;
        e->pos.z = pos->z;
        e->length = 0.0f;
        e++;
    }
    trail->head = 0;
}

void PartyTrailRefill(void) {
    s32 place = 0;
    s32 i;
    s32 count = 0;
    f32 *from;
    ChrTrail *trail = PartyGetState()->trail;
    trail->head = 0;
    from = PartyMemberGet(0)->model->pos;
    for (i = 1; i < 4; i++) {
        FieldActor *o = PartyMemberGet(i);
        if (o != 0) {
            f32 *to = o->model->pos;
            f32 dx;
            f32 dz;
            f32 step;
            s32 k;
            s32 end;
            count = 5;
            o->df = count;
            end = place + count;
            dx = to[0] - from[0];
            dz = to[1] - from[1];
            step = sqrtf((((dx / 5.0f) * (dx / 5.0f)) + ((dz / 5.0f) * (dz / 5.0f))) + ((dz / 5.0f) * (dz / 5.0f)));

            for (k = place; k < end + 2; k++) {
                f32 r = (k - place) / 5.0f;
                TrailPoint *e = &trail->points[k];
                e->floor = 0;
                e->pos.x = from[0] + (dx * r);
                e->pos.y = from[1] + (dz * r);
                e->pos.z = from[2] + (dz * r);
                e->length = step;
            }
            place = end;
            from = to;
        }
    }
    trail->head = 0;
}
