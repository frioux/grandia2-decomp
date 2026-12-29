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
    void *script;
} Obj1D4518;
extern s32 gMapSphereHitMask;
extern s32 mapPolyHitFlags;
extern void ChrTenantStepMove(Obj1D4518 *o, void *script);
extern Floor1D4518 *MapSphereMove(f32 *pos, f32 *vel, f32 radius);
extern void ChrTrailPush(void *trail, f32 *pos, s32 frame);
extern void ChrTenantUpdateChain(Obj1D4518 *o);
extern void ObjSetMotionNumberTenantModel(Model1D4518 *m, s32 motion);
extern void ObjMotionHoldEndTenantModel(Model1D4518 *m);
extern f32 InvSqrt(f32 x);

/* moves a figure by its velocity, against the map, and turns it that way */
void ChrTenantMoveUpdate(Obj1D4518 *o) {
    f32 next[4];
    Model1D4518 *m = o->model;
    f32 *vel;
    f32 *p;
    f32 x;
    f32 y;
    f32 z;
    f32 len;
    s32 n; /* the speed over the ground, then what the map is asked for */

    if (o->script != 0) {
        ChrTenantStepMove(o, o->script);
    }
    do {
        if (o->floor == 0) {
            break;
        }
        if (o->floor->kind != 0x10) {
            break;
        }
        if (!(o->floor->flags & 1)) {
            break;
        }
        o->model->pos[0] += o->floor->move[0];
        o->model->pos[1] += o->floor->move[1];
        o->model->pos[2] += o->floor->move[2];
    } while (0);

    x = o->vel[0];
    vel = o->vel;
    z = o->vel[2];
    n = sqrtf(x * x + z * z);
    do {
        if (!(o->flags & 4)) {
            break;
        }
        if (o->floor != 0 && n < 0.01f) {
            o->vel[1] = 0.0f;
            break;
        }
        if (o->vel[1] == 0.0f) {
            o->vel[1] -= 8.166667f;
        } else {
            o->vel[1] -= 16.333334f;
        }
        if (o->vel[1] < -200.0f) {
            o->vel[1] = -200.0f;
        }
    } while (0);

    p = vel;
    x = *p++;
    y = *p++;
    z = *p;
    len = sqrtf(x * x + y * y + z * z);
    while (!(len < 0.01f)) {
        n = (o->flags >> 10) & 3;
        if (!(o->flags & 0x10)) {
            if (n & 2) {
                n |= 4;
            }
        }
        if (n == 0) {
            break;
        }
        gMapSphereHitMask = n;
        o->floor = MapSphereMove(m->pos, vel, o->radius);
        o->touched = mapPolyHitFlags;
        if (mapPolyHitFlags & 4) {
            o->vel[0] = 0.0f;
            o->vel[1] = 0.0f;
            o->vel[2] = 0.0f;
        }
        break;
    }

    if (o->flags & 0x10) {
        o->lead->flags &= 0xF;
        if (o->lead->trail != 0) {
            do {
                if (o->lead->flags & 8) {
                    break;
                }
                if (o->speed < 0.1f) {
                    goto noTrail;
                }
                if (o->pose == 0x15) {
                    goto noTrail;
                }
            } while (0);
            do {
                ChrTrailPush(o->lead->trail, o->model->pos, o->model->frame);
                o->lead->flags |= 0x10;
            } while (0);
            ChrTenantUpdateChain(o);
        }
    }
noTrail:
    x = vel[0];
    y = vel[1];
    z = vel[2];
    p = next;
    p[0] = o->model->pos[0] + x;
    p[1] = o->model->pos[1] + y;
    p[2] = o->model->pos[2] + z;
    o->model->pos[0] = p[0];
    o->model->pos[1] = p[1];
    o->model->pos[2] = p[2];
    o->speed = sqrtf(x * x + y * y + z * z);

    do {
        f32 pace;

        if (o->flags & 0x40) {
            break;
        }
        m->bits |= 0xC00;
        pace = sqrtf(x * x + z * z);
        if (o->unkA & 2) {
            ObjSetMotionNumberTenantModel(m, 4);
            break;
        }
        if (pace < 0.01f) {
            ObjSetMotionNumberTenantModel(m, 1);
            break;
        }
        if (pace < 0.1f) {
            ObjSetMotionNumberTenantModel(m, 1);
            break;
        }
        if (pace < 11.99f) {
            ObjSetMotionNumberTenantModel(m, 2);
            break;
        }
        ObjSetMotionNumberTenantModel(m, 3);
    } while (0);

    do {
        f32 sq;
        f32 inv;

        if (!(o->flags & 0x80)) {
            break;
        }
        sq = x * x + z * z;
        if (sqrtf(sq) < 0.1f) {
            break;
        }
        inv = InvSqrt(sq);
        x *= inv;
        z *= inv;
        if (z > 1.0f) {
            z = 1.0f;
        }
        if (z < -1.0f) {
            z = -1.0f;
        }
        if (x > 0.0f) {
            o->heading = -(s32)(acosf(-z) * 65536.0 / 6.283184);
            break;
        }
        o->heading = (s32)(acosf(-z) * 65536.0 / 6.283184);
    } while (0);

    o->heading &= 0xFFFF;
    if (o->heading & 0x8000) {
        o->heading += 0xFFFF0000;
    }
    o->model->angle = (o->heading - 0x8000) & 0xFFFF;
    ObjMotionHoldEndTenantModel(m);
    if (o->floor != 0 && o->script == 0) {
        if (sqrtf(x * x + z * z) > 0.5f) {
            o->vel[0] *= 0.5f;
            o->vel[2] *= 0.5f;
        } else {
            o->vel[0] = 0.0f;
            o->vel[2] = 0.0f;
        }
    }
}
