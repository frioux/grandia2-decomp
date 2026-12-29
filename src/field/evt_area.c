/* Event areas: the zones of a map that start events, their movement and hit tests. */
#include "common.h"
#include "field_msg.h"
#include "field_vec.h"
#include "slots.h"
#include "field_evtarea.h"
#include "field_tenant.h"
#include "field_pad.h"

typedef struct {
    u8 unk0[0x8];
    f32 pos[3];
    u8 unk14[0x40];
    f32 offset[3];
} Prop;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

extern EvtAreaTable gEvtAreaTable;
extern void *FldMemAlloc(s32 size);
extern s32 gEvtAreaPartyInsideMask;
extern s32 gEvtAreaTenantInsideMask;
extern s32 gEvtAreaStepSoundPriority;
extern s32 gEvtAreaStepSound;
extern s32 gFieldInputLock;
void PartyMoveFlagWrite(s32);
TenantChr *ChrTenantGet(s32);
Prop *FldObjGet(s32);
FieldActor *PartyGetMemberById(s32);
f32 *PartyLeaderGetPosition(void);
void MtxTranslateVec(Vec4 *);
void MtxRotateVec(s32 *);
void MtxTransformFull(Vec4 *, Vec4 *);
extern Vec4 gEvtAreaBoxFaceNormals[];
void MtxScaleV(f32 *);
void DbgDrawBox(void *, void *, u32);
void DbgDrawLine(Vec4 *, Vec4 *, u32);
void DbgDrawSphere(void *, u32, f32);
void DbgDrawCylinder(Vec4 *, u32, f32, f32);
void DbgDrawTriangle(Vec4 *, Vec4 *, Vec4 *, u32);

s32 EvtAreaTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirEvtArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirEvtArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirEvtArea(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirEvtArea(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterDirEvtArea(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirEvtArea(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecAddPointEvtArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSubPointEvtArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWEvtArea(f32 *v) {
    f32 x = (s32)v[0];

    v[0] = -v[3];
    v[3] = x;
}

void VecScaleEvtArea(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecMidEvtArea(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

/* 1 / sqrt */
void VecAddEvtArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

/* 1 / sqrt */
void VecSubEvtArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

/* 1 / sqrt */
void VecMulEvtArea(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3EvtArea(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecCopyEvtArea(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterEvtArea(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeEvtArea(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecCrossEvtArea(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotEvtArea(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisEvtArea(f32 *in, f32 *out) {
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

void EvtAreaInit(void) {
    gEvtAreaTable.count = 0;
    evtAreas = &gEvtAreaTable;
}

void EvtAreaAlloc(s32 count) {
    EvtArea *areas;

    evtAreas->count = count;
    if (count != 0) {
        areas = FldMemAlloc(count * sizeof(EvtArea));
        if (areas != NULL) {
            evtAreas->areas = areas;
            return;
        }
        evtAreas->count = 0;
        evtAreas->areas = NULL;
    }
}

s32 EvtAreaGetUse(void) {
    return evtAreaUse;
}

void EvtAreaSetUse(s32 use) {
    evtAreaUse = use;
}

void EvtAreaClearCount(void) {
    evtAreas->count = 0;
}

void EvtAreaSetCount(s32 count) {
    evtAreas->count = count;
}

s32 EvtAreaGetCount(void) {
    return evtAreas->count;
}

/* Finds who stands in each of the map's event areas and what that sets off. */
void EvtAreaUpdate(void) {
    f32 at[3];
    s32 n;
    s32 i;
    s32 j;
    s32 pushed;
    s32 hit;
    s32 diff;
    s32 old;
    s32 on;
    s32 off;
    EvtArea *a;
    FieldActor *m;
    TenantChr *e;
    Prop *q;

    if (evtAreaUse == 0) {
        return;
    }
    pushed = 0;
    n = evtAreas->count;
    gEvtAreaStepSoundPriority = 0;
    gEvtAreaPartyInsideMask = 0;
    gEvtAreaTenantInsideMask = 0;
    PartyMoveFlagWrite(3);
    if (!(gFieldInputLock & 1)) {
        pushed = gFieldPad->pressed & 4;
    }
    for (i = 0; i < n; i++) {
        a = &evtAreas->areas[i];
        if (!(a->flags & 1)) {
            a->result = 0;
            continue;
        }
        if ((a->result & 1) && (a->flags & 2)) {
            a->result = 0;
            a->flags &= 0xFE;
            continue;
        }
        a->result = 0;
        switch (a->target) {
        case 0:
        case 3:
            if (a->mode == 0 && pushed == 0) {
                a->result = 0;
                continue;
            }
            hit = 0;
            if (a->chk & 1) {
                for (j = 0; j < 4; j++) {
                    m = PartyMemberGet(j);
                    if (m == 0) {
                        break;
                    }
                    if ((m->attr & 1) && EvtAreaHitTest(m->model->pos, a, 40.0f)) {
                        hit |= 1 << j;
                    }
                }
            }
            if (a->chk & 2) {
                for (j = 0; (e = ChrTenantGet(j)) != 0; j++) {
                    if ((e->flags & 0x10) && EvtAreaHitTest(e->model->pos, a, e->radius)) {
                        hit |= 1;
                        break;
                    }
                }
            }
            if (a->chk & 4) {
                for (j = 0; (e = ChrTenantGet(j)) != 0; j++) {
                    if (!(e->flags & 0x10) && EvtAreaHitTest(e->model->pos, a, e->radius)) {
                        hit |= 1;
                        break;
                    }
                }
            }
            if (a->chk & 8) {
                for (j = (s16)a->start; j < (s16)a->start + a->count; j++) {
                    q = FldObjGet(j);
                    if (q == 0) {
                        break;
                    }
                    at[0] = q->pos[0] + q->offset[0];
                    at[1] = q->pos[1] + q->offset[1];
                    at[2] = q->pos[2] + q->offset[2];
                    if (EvtAreaHitTest(at, a, 0.0f)) {
                        hit |= 1;
                        break;
                    }
                }
            }
            old = a->state;
            a->state = hit;
            diff = hit ^ old;
            off = old & diff;
            on = hit & diff;
            switch (a->mode) {
            case 0:
                if (hit & 1) {
                    a->result |= 1;
                }
                a->result |= (hit & 0xF) << 4;
                break;
            case 1:
                if (on & 1) {
                    a->result |= 3;
                } else {
                    a->result |= 2;
                }
                a->result |= (on & 0xF) << 4;
                break;
            case 2:
                if (off & 1) {
                    a->result |= 5;
                } else {
                    a->result |= 4;
                }
                a->result |= (off & 0xF) << 4;
                break;
            case 3:
                if (hit) {
                    a->result |= 7;
                } else {
                    a->result |= 6;
                }
                a->result |= (hit & 0xF) << 4;
                break;
            case 4:
                if (hit & 1) {
                    a->result |= 9;
                } else {
                    a->result |= 8;
                }
                a->result |= (hit & 0xF) << 4;
                break;
            }
            if (a->target == 3 && (a->result & 0x11) == 0x11 && (s16)a->start >= gEvtAreaStepSoundPriority) {
                gEvtAreaStepSoundPriority = (s16)a->start;
                gEvtAreaStepSound = a->count;
            }
            break;
        case 1:
            if (EvtAreaHitTest(PartyLeaderGetPosition(), a, 40.0f)) {
                PartyMoveFlagWrite(2);
            }
            break;
        case 4:
            for (j = 1; j < 10; j++) {
                m = PartyGetMemberById(j);
                if (m != 0 && EvtAreaHitTest(m->model->pos, a, 40.0f)) {
                    gEvtAreaPartyInsideMask |= 1 << j;
                    if (m->model->pressed < 4) {
                        m->model->pressed++;
                    }
                }
            }
            for (j = 0; (e = ChrTenantGet(j)) != 0; j++) {
                if (EvtAreaHitTest(e->model->pos, a, e->radius)) {
                    gEvtAreaTenantInsideMask |= 1 << j;
                    if (e->model->pressed < 4) {
                        e->model->pressed++;
                    }
                }
            }
            break;
        }
    }
    for (j = 1; j < 10; j++) {
        m = PartyGetMemberById(j);
        if (m != 0 && !((gEvtAreaPartyInsideMask >> j) & 1) && m->model->pressed != 0) {
            m->model->pressed--;
        }
    }
    for (j = 0; (e = ChrTenantGet(j)) != 0; j++) {
        if (!((gEvtAreaTenantInsideMask >> j) & 1) && e->model->pressed != 0) {
            e->model->pressed--;
        }
    }
}

void EvtAreaClearMoveAll(void) {
    s32 i;
    s32 n = evtAreas->count;

    for (i = 0; i < n; i++) {
        s32 *v = (s32 *)evtAreas->areas[i].move;

        *v++ = 0;
        *v++ = 0;
        *v = 0;
    }
}

/* Says whether a sphere touches an area: first roughly, then by its shape. */
s32 EvtAreaHitTest(f32 *pos, EvtArea *a, f32 r) {
    Vec4 at, ofs;
    f32 *p;
    f32 x, y, z, dx, dy, dz, d, radius;
    f32 scale;
    s32 i;

    x = a->pos[0];
    y = a->pos[1];
    z = a->pos[2];
    if (a->link != 0) {
        x += a->link->pos[0];
        y += a->link->pos[1];
        z += a->link->pos[2];
    }
    if (a->flags & 4) {
        p = (f32 *)a->rot;
        at.x = x;
        at.y = y;
        at.z = z;
        ofs.x = a->ofs[0];
        ofs.y = a->ofs[1];
        ofs.z = a->ofs[2];
        ofs.w = 1.0f;
        njPushMatrixEx();
        njUnitMatrix(0);
        MtxTranslateVec(&at);
        MtxRotateVec((s32 *)p);
        MtxTransformFull(&ofs, &ofs);
        njPopMatrixEx();
        x = ofs.x;
        y = ofs.y;
        z = ofs.z;
    }
    dx = pos[0] - x;
    dy = pos[1] - y;
    dz = pos[2] - z;
    d = sqrtf(dx * dx + dy * dy + dz * dz);
    radius = a->radius;
    if (a->flags & 8) {
{
        p = a->scale;
        scale = 0.0f;
        for (i = 0; i < 3; i++) {
            f32 v = *p++;

            if (scale < v) {
                scale = v;
            }
        }
}
        radius *= scale;
    }
    if (d < r + radius) {
        switch (a->shape) {
        case 0:
            return EvtAreaHitBox(pos, r, a);
        case 1:
            return EvtAreaHitCapsule(pos, r, a);
        case 2:
            return EvtAreaHitCylinder(pos, r, a);
        case 3:
            return 1;
        }
        return 1;
    }
    return 0;
}

/* Whether pos is within r of an area that is a box: inside all six of its sides. */
s32 EvtAreaHitBox(f32 *pos, f32 r, EvtArea *a) {
    Vec4 n;
    Vec4 c;
    Vec4 at;
    f32 ax, ay, az;
    f32 sx, sy, sz;
    f32 cx, cy, cz;
    f32 nx, ny, nz;
    f32 x, y, z;
    f32 *p;
    s32 turned;
    s32 hit;
    s32 i;
    s8 flags;

    flags = a->flags;
    hit = 1;
    turned = 0;
    if (flags & 4) {
        turned = 1;
    }
    njPushMatrixEx();
    ax = a->pos[0];
    ay = a->pos[1];
    az = a->pos[2];
    if (a->link != 0) {
        ax += a->link->pos[0];
        ay += a->link->pos[1];
        az += a->link->pos[2];
    }
    sx = sy = sz = 1.0f;
    if (flags & 8) {
        sx = a->scale[0];
        sy = a->scale[1];
        sz = a->scale[2];
    }
    for (i = 0; i < 6; i++) {
        p = &gEvtAreaBoxFaceNormals[i].x;
        nx = *p++;
        ny = *p++;
        nz = *p;
        x = a->shapeData.box[0];
        y = a->shapeData.box[1];
        z = a->shapeData.box[2];
        x *= 0.5f;
        y *= 0.5f;
        z *= 0.5f;
        x *= sx;
        y *= sy;
        z *= sz;
        x *= nx;
        y *= ny;
        z *= nz;
        if (turned) {
            cx = a->ofs[0];
            cy = a->ofs[1];
            cz = a->ofs[2];
            x += cx;
            y += cy;
            z += cz;
            c.x = x;
            c.y = y;
            c.z = z;
            c.w = 1.0f;
            at.x = ax;
            at.y = ay;
            at.z = az;
            at.w = 1.0f;
            n.x = nx;
            n.y = ny;
            n.z = nz;
            n.w = 0.0f;
            njUnitMatrix(0);
            MtxTranslateVec(&at);
            MtxRotateVec(a->rot);
            MtxTransformFull(&n, &n);
            MtxTransformFull(&c, &c);
            cx = c.x;
            cy = c.y;
            cz = c.z;
            nx = n.x;
            ny = n.y;
            nz = n.z;
        } else {
            cx = x + ax;
            cy = y + ay;
            cz = z + az;
        }
        p = pos;
        x = *p++;
        y = *p++;
        z = *p;
        x -= cx;
        y -= cy;
        z -= cz;
        if (r < x * nx + y * ny + z * nz) {
            if (a != 0 || turned) { /* matching quirk: both arms are the same */
                hit = 0;
                break;
            } else {
                hit = 0;
                break;
            }
        }
    }
    njPopMatrixEx();
    return hit;
}

s32 EvtAreaHitCapsule(f32 *pos, f32 r, EvtArea *a) {
    Vec4 p;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 len2;
    f32 inv;
    f32 len;
    f32 x, y, z;
    f32 *va = a->shapeData.capsule.a;
    f32 *vb = a->shapeData.capsule.b;
    p.x = pos[0] - a->pos[0];
    p.y = pos[1] - a->pos[1];
    p.z = pos[2] - a->pos[2];
    if (a->flags & 8) {
        z = a->scale[0];
        va[0] *= z;
        va[1] *= z;
        va[2] *= z;
        vb[0] *= z;
        vb[1] *= z;
        vb[2] *= z;
    }
    dx = a->shapeData.capsule.b[0] - a->shapeData.capsule.a[0];
    dy = a->shapeData.capsule.b[1] - a->shapeData.capsule.a[1];
    dz = a->shapeData.capsule.b[2] - a->shapeData.capsule.a[2];
    ex = p.x - a->shapeData.capsule.a[0];
    ey = p.y - a->shapeData.capsule.a[1];
    ez = p.z - a->shapeData.capsule.a[2];
    len2 = ((dx * dx) + (dy * dy)) + (dz * dz);
    inv = InvSqrt(len2);
    len = sqrtf(len2);
    z = (((dx * ex) + (dy * ey)) + (dz * ez)) * inv;
    if (len < z) {
        x = p.x;
        y = p.y;
        z = p.z;
        x -= a->shapeData.capsule.a[0];
        y -= a->shapeData.capsule.a[1];
        z -= a->shapeData.capsule.a[2];
        if ((x * x + y * y + z * z) < (r * r)) {
            return 1;
        }
        return 0;
    }
    if (z < 0.0f) {
        x = p.x;
        y = p.y;
        z = p.z;
        x -= a->shapeData.capsule.a[0];
        y -= a->shapeData.capsule.a[1];
        z -= a->shapeData.capsule.a[2];
        if ((x * x + y * y + z * z) < (r * r)) {
            return 1;
        }
        return 0;
    }
    z *= inv;
    {
        x = ex - (dx * z);
        y = ey - (dy * z);
        z = ez - (dz * z);
        if ((r * r) < (x * x + y * y + z * z)) {
            return 0;
        }
    }
    return 1;
}

/* Says whether a sphere at pos touches a cylinder-shaped area. */
s32 EvtAreaHitCylinder(f32 *posv, f32 r, EvtArea *a) {
    Vec4 *pos = (Vec4 *)posv;
    Vec4 d, axis, closest, low, top, base;
    f32 radius, height, inv, t;
    s8 flags;

    flags = a->flags;
    radius = a->shapeData.cylinder.radius;
    height = a->shapeData.cylinder.height;
    base.x = a->pos[0];
    base.y = a->pos[1];
    base.z = a->pos[2];
    if (a->link != 0) {
        base.x += a->link->pos[0];
        base.y += a->link->pos[1];
        base.z += a->link->pos[2];
    }
    low.x = base.x + a->shapeData.box[0];
    low.y = base.y + a->shapeData.box[1];
    low.z = base.z + a->shapeData.box[2];
    /* a turned area (4) gets no turning here: both ways are the same */
    if (flags & 4) {
        if (flags & 8) {
            radius *= a->scale[0];
            height *= a->scale[1];
        }
        top.x = low.x;
        top.y = low.y + height;
        top.z = low.z;
    } else {
        if (flags & 8) {
            radius *= a->scale[0];
            height *= a->scale[1];
        }
        top.x = low.x;
        top.y = low.y + height;
        top.z = low.z;
    }
    VecSubEvtArea(&axis, pos, &low);
    VecSubEvtArea(&d, &top, &low);
    d.w = 0.0f;
    inv = VuVecDot(&d, &d);
    height = sqrtf(inv);
    inv = InvSqrt(inv);
    axis.w = 0.0f;
    t = VuVecDot(&d, &axis) * inv;
    if (height < t) {
        return 0;
    }
    if (t < 0.0f) {
        return 0;
    }
    r += radius;
    VecScale3EvtArea(&d, t * inv);
    VecSubEvtArea(&closest, &axis, &d);
    closest.w = 0.0f;
    r *= r;
    if (r < VuVecDot(&closest, &closest)) {
        return 0;
    }
    return 1;
}

EvtArea *EvtAreaGet(s32 index) {
    if (index < 0 || index >= evtAreas->count) {
        return NULL;
    }
    return &evtAreas->areas[index];
}

EvtArea *EvtAreaFindById(s32 id) {
    s32 i;

    for (i = 0; i < evtAreas->count; i++) {
        if (evtAreas->areas[i].id == id) {
            return &evtAreas->areas[i];
        }
    }
    return NULL;
}

/* Looks for the id and throws the answer away. */
void EvtAreaFindByIdNoResult(s32 id) {
    s32 n = evtAreas->count;
    s32 i = 0;
    EvtArea *area;

    if (i < n) {
        area = evtAreas->areas;
        do {
            i++;
            if (area->id == id) {
                return;
            }
            area++;
        } while (i < n);
    }
}

static inline void vset(f32 *d, f32 x, f32 y, f32 z) {
    d[0] = x;
    d[1] = y;
    d[2] = z;
}

void EvtAreaSetDefault(s32 arg0, EvtArea *arg1) {
    EvtArea *o = &evtAreas->areas[arg0];

    o->state = 1;
    o->id = 0;
    o->shape = 0;
    o->mode = 0;
    o->unkA = 2;
    o->ofs[1] = 50.0f;
    o->link = NULL;
    o->chk = 0;
    o->ofs[0] = 100.0f;
    o->ofs[2] = 100.0f;
    o->radius = 86.6025f;
    vset(arg1->shapeData.box, 100.0f, 100.0f, 100.0f);
    arg1->result = 0;
}

/* Draws one event area, for debugging. */
s32 EvtAreaDebugDraw(EvtArea *o) {
    Vec4 a, b, c, d;
    Vec4 pos, offset, size;
    u32 color;
    FieldActorModel *m;
    f32 s;

    color = (o->flags & 1) ? 0xFFC00000 : 0xFF0000C0;
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    m = o->link;
    if (m != 0) {
        pos.x = m->pos[0];
        pos.y = m->pos[1];
        pos.z = m->pos[2];
    }
    pos.x += o->pos[0];
    pos.y += o->pos[1];
    pos.z += o->pos[2];
    switch (o->shape) {
    case 0:
        if (o->flags & 4) {
            (*(void (**)(void))njPushMatrixExSlot)();
            VecCopyEvtArea(&offset, o->ofs);
            MtxTranslateVec(&pos);
            MtxRotateVec(o->rot);
            if (o->flags & 8) {
                MtxScaleV(o->scale);
            }
            DbgDrawBox(o->ofs, o->shapeData.box, color);
            njPopMatrixEx();
        } else if (o->flags & 8) {
            size.x = o->shapeData.box[0] * o->scale[0];
            size.y = o->shapeData.box[1] * o->scale[0];
            size.z = o->shapeData.box[2] * o->scale[0];
            DbgDrawBox(&pos, &size, color);
        } else {
            DbgDrawBox(&pos, o->shapeData.box, color);
        }
        break;
    case 1:
        VecCopyEvtArea(&a, o->shapeData.box);
        VecCopyEvtArea(&b, &o->shapeData.cylinder.radius);
        if (o->flags & 8) {
            VecMulEvtArea(&a, &a, o->scale);
            VecAddEvtArea(&a, &a, &pos);
            VecMulEvtArea(&b, &b, o->scale);
            VecAddEvtArea(&b, &b, &pos);
        } else {
            VecAddEvtArea(&a, &a, &pos);
            VecAddEvtArea(&b, &b, &pos);
        }
        VecCopyEvtArea(&c, &a.x);
        VecCopyEvtArea(&d, &b.x);
        DbgDrawLine(&a, &b, color);
        c.y += o->shapeData.box[6];
        d.y += o->shapeData.box[6];
        DbgDrawTriangle(&a, &b, &c, color);
        DbgDrawTriangle(&b, &c, &d, color);
        break;
    case 2:
        a.x = o->shapeData.box[0] + pos.x;
        a.y = o->shapeData.box[1] + pos.y;
        a.z = o->shapeData.box[2] + pos.z;
        if (o->flags & 8) {
            DbgDrawCylinder(&a, color, o->shapeData.cylinder.radius * o->scale[0], o->shapeData.cylinder.height * o->scale[1]);
        } else {
            DbgDrawCylinder(&a, color, o->shapeData.cylinder.radius, o->shapeData.cylinder.height);
        }
        break;
    case 3:
        if (o->flags & 4) {
            (*(void (**)(void))njPushMatrixExSlot)();
            VecCopyEvtArea(&offset, o->ofs);
            MtxTranslateVec(&pos);
            MtxRotateVec(o->rot);
            if (o->flags & 8) {
                MtxScaleV(o->scale);
            }
            DbgDrawSphere(o->ofs, color, o->radius);
            njPopMatrixEx();
        } else if (o->flags & 8) {
            s = o->scale[0];
            size.x = o->shapeData.box[0] * s;
            size.y = o->shapeData.box[1] * s;
            size.z = o->shapeData.box[2] * s;
            DbgDrawSphere(&pos, color, o->radius * s);
        } else {
            DbgDrawBox(&pos, o->shapeData.box, color);
        }
        break;
    }
    return 0;
}

void EvtAreaDebugDrawList(void) {
    s32 i;

    for (i = 0; i < evtAreas->count; i++) {
        EvtAreaDebugDraw(&evtAreas->areas[i]);
    }
}

s32 EvtAreaGetResult(s32 i) {
    EvtArea *o;

    if (i < 0) {
        return 0;
    }
    if (i > evtAreas->count) {
        return 0;
    }
    o = &evtAreas->areas[i];
    if (!(o->flags & 1)) {
        return o->result & 0xFE;
    }
    return o->result;
}

void EvtAreaEnable(EvtArea *area) {
    area->flags |= 1;
}

void EvtAreaDisable(EvtArea *area) {
    area->flags &= ~1;
}

s32 EvtAreaIsEnabled(EvtArea *area) {
    return area->flags & 1;
}
