/* Score 5150: register allocation and the order of the float work. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[4];
    s32 angle;
    u8 pad1C[0x16];
    u16 bits;
    u8 pad34[4];
    s16 frame;
} Model1D4518;
typedef struct  {
    s16 kind;
    u8 pad2[5];
    u8 flags;
    u8 pad8[0x18];
    f32 move[3];
} Floor1D4518;
typedef struct  {
    u8 pad0[7];
    u8 flags;
    u8 pad8[0x4C];
    void *trail;
} Lead1D4518;
typedef struct  {
    u8 pad0[6];
    u16 touched;
    u16 flags;
    u16 unkA;
    Model1D4518 *model;
    u8 pad10[4];
    f32 speed;
    f32 vel[3];
    s32 heading;
    u8 pad28[0x1D];
    s8 pose;
    u8 pad46[6];
    Lead1D4518 *lead;
    u8 pad50[0x60];
    f32 radius;
    Floor1D4518 *floor;
    s32 script;
} Obj1D4518;
extern s32 gMapSphereHitMask;
extern s32 mapPolyHitFlags;
extern void ChrTenantStepMove(s32 script);
extern Floor1D4518 *MapSphereMove(f32 *pos, f32 *vel, f32 radius);
extern void ChrTrailPush(void *trail, f32 *pos, s32 frame);
extern void ChrTenantUpdateChain(Obj1D4518 *o);
extern void ObjSetMotionNumberTenantModel(Model1D4518 *m, s32 motion);
extern void ObjMotionHoldEndTenantModel();
extern f32 InvSqrt(f32 x);

void ChrTenantMoveUpdate(Obj1D4518 *o) {
    f32 k_0_0f = 0.0f;
    f32 next[4];
    Model1D4518 *m = o->model;
    Model1D4518 *to_2;
    Floor1D4518 *floor;
    Lead1D4518 *lead;
    f32 *v;
    f32 x;
    f32 y;
    f32 z;
    f32 len;
    f32 inv;
    s32 slide;
    u32 touch;
    s32 heading;
    if (o->script != 0) {
        ChrTenantStepMove(o->script);
    }
    floor = o->floor;
    if (((floor != 0) && (floor->kind == 0x10)) && (floor->flags & 1)) {
        Model1D4518 *to;
        to = o->model;
        to->pos[0] += floor->move[0];
        to->pos[1] += floor->move[1];
        to->pos[2] += floor->move[2];
    }
    x = o->vel[0];
    z = o->vel[2];
    slide = sqrtf((x * x) + (z * z));
    v = o->vel;
    if (o->flags & 4) {
        if ((o->floor != 0) && (slide < 0.01f)) {
            o->vel[1] = k_0_0f;
        } else {
            o->vel[1] -= (o->vel[1] == k_0_0f) ? (8.166667f) : (16.333334f);
            if (o->vel[1] < (-200.0f)) {
                o->vel[1] = -200.0f;
            }
        }
    }
    x = *(v++);
    y = v[0];
    z = v[1];
    len = sqrtf(((x * x) + (y * y)) + (z * z));
    if (!(len < 0.01f)) {
        touch = (o->flags >> 10) & 3;
        if (!(o->flags & 0x10)) {
            if (touch & 2) {
                touch |= 4;
            }
        }
        if (touch != 0) {
            gMapSphereHitMask = touch;
            o->floor = MapSphereMove(o->model->pos, o->vel, o->radius);
            o->touched = mapPolyHitFlags;
            if (mapPolyHitFlags & 4) {
                o->vel[0] = k_0_0f;
                o->vel[1] = k_0_0f;
                o->vel[2] = k_0_0f;
            }
        }
    }
    if (o->flags & 0x10) {
        Model1D4518 *to;
        o->lead->flags &= 0xF;
        lead = o->lead;
        if (lead->trail != 0) {
            if ((lead->flags & 8) || ((!(o->speed < 0.1f)) && (o->pose != 0x15))) {
                to = o->model;
                ChrTrailPush(lead->trail, to->pos, to->frame);
                o->lead->flags |= 0x10;
                ChrTenantUpdateChain(o);
            }
        }
    }
    to_2 = o->model;
    x = o->vel[0];
    y = o->vel[1];
    z = o->vel[2];
    next[0] = to_2->pos[0] + x;
    next[1] = to_2->pos[1] + y;
    next[2] = to_2->pos[2] + z;
    to_2->pos[0] = next[0];
    to_2->pos[1] = next[1];
    to_2->pos[2] = next[2];
    o->speed = sqrtf(((x * x) + (y * y)) + (z * z));
    do {
    }
    while (0);
    if (!(o->flags & 0x40)) {
        m->bits |= 0xC00;
        len = sqrtf((x * x) + (z * z));
        if (o->unkA & 2) {
            ObjSetMotionNumberTenantModel(m, 4);
        } else
            if (len < 0.01f) {
            ObjSetMotionNumberTenantModel(m, 1);
        } else
            if (len < 0.1f) {
            ObjSetMotionNumberTenantModel(m, 1);
        } else
            if (len < 11.99f) {
            ObjSetMotionNumberTenantModel(m, 2);
        } else {
            ObjSetMotionNumberTenantModel(m, 3);
        }
    }
    if (o->flags & 0x80) {
        len = (x * x) + (z * z);
        if (!(sqrtf(len) < 0.1f)) {
            inv = InvSqrt(len);
            z *= inv;
            x *= inv;
            if (1.0f < z) {
                z = 1.0f;
            }
            if (z < (-1.0f)) {
                z = -1.0f;
            }
            if (k_0_0f < x) {
                heading = -((s32) ((acosf(-z) * 65536.0) / 6.283184));
            } else {
                heading = (acosf(-z) * 65536.0) / 6.283184;
            }
            o->heading = heading;
        }
    }
    o->heading &= 0xFFFF;
    if (o->heading & 0x8000) {
        o->heading += 0xFFFF0000;
    }
    o->model->angle = (o->heading - 0x8000) & 0xFFFF;
    ObjMotionHoldEndTenantModel(m, touch);
    if ((o->floor != 0) && (o->script == 0)) {
        if (0.5f < sqrtf((x * x) + (z * z))) {
            o->vel[0] *= 0.5f;
            o->vel[2] *= 0.5f;
        } else {
            o->vel[0] = (o->vel[2] = k_0_0f);
        }
    }
}
