/* Townspeople walking: moving towards a point, picking a point of the tenant area, turning to the player to be talked to. */
#include "common.h"
#include "slots.h"
#include "field_tenant.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef f32 Vec4Array[4] __attribute__((aligned(16)));

f32 VuVecDot(Vec4 *, Vec4 *);
f32 InvSqrt(f32);
void ChrTenantAreaGetPoint(TenantChr *, s32, f32 *);
extern u16 gMsgState;

/* Sets a character's velocity towards a place, at most n a frame. */
s32 ChrTenantMoveToward(TenantChr *c, f32 *tgt, s32 n, s32 k) {
    Vec4 d;
    f32 *pos;
    f32 sq, len;
    f32 inv;
    f32 s;
    f32 vy;
    f32 gy;
    f32 ty;
    f32 diff;

    if (n == 0) {
        return 0;
    }
    pos = c->model->pos;
    d.x = tgt[0] - pos[0];
    d.y = 0.0f;
    d.z = tgt[2] - pos[2];
    d.w = 0.0f;
    if (c->flags & TENANT_FLY_MOVE) {
        sq = VuVecDot(&d, &d);
        inv = InvSqrt(sq);
        len = sqrtf(sq);
        if (n < len) {
            s = inv * n;
            c->vel[0] = d.x * s;
            c->vel[2] = d.z * s;
            vy = c->vel[1];
            if (vy <= 0.0f) {
                if (c->area != 0) {
                    c->vel[1] = 0.0f;
                    return 0;
                }
                gy = c->model->pos[1];
                if (0.0f <= gy) {
                    ty = c->from[1];
                    if (0.0f <= ty) {
                        diff = gy - ty;
                    } else {
                        diff = gy + __builtin_fabsf(ty);
                    }
                } else {
                    if (!(0.0f <= c->from[1])) {
                        diff = __builtin_fabsf(c->from[1]) - __builtin_fabsf(gy);
                    }
                }
                if (__builtin_fabsf(diff) > 16.333334f) {
                    if (diff < __builtin_fabsf(vy)) {
                        c->vel[1] = -diff + 16.333334f;
                        return 0;
                    }
                } else {
                    c->vel[1] = 0.0f;
                    return 0;
                }
            }
            return 1;
        }
        c->vel[0] = d.x;
        if (c->flags & TENANT_GROUND) {
            c->vel[1] = 0.0f;
        } else {
            c->vel[1] = d.y;
        }
        c->vel[2] = d.z;
        return 0;
    }
    sq = VuVecDot(&d, &d);
    inv = InvSqrt(sq);
    len = sqrtf(sq);
    if (!(c->flags & TENANT_GROUND)) {
        d.y = tgt[1] - pos[1];
    }
    if (n < len) {
        s = inv * n;
        c->vel[0] = d.x * s * k;
        c->vel[1] = d.y * s * k;
        c->vel[2] = d.z * s * k;
        if (c->flags & TENANT_GROUND) {
            if (__builtin_fabsf(d.x) < 0.5f && __builtin_fabsf(d.z) < 0.5f) {
                c->speed = len;
                c->vel[0] = 0.0f;
                c->vel[1] = 0.0f;
                c->vel[2] = 0.0f;
                return 0;
            }
        }
        return 1;
    }
    c->vel[0] = d.x * k;
    c->vel[1] = d.y * k;
    c->vel[2] = d.z * k;
    return 0;
}

/* Sets the velocity towards a place on the ground, at most n a frame; says
 * whether it is still further off than that. */
s32 ChrMoveTowardPos(FieldActor *o, f32 *tgt, s32 n, s32 k) {
    Vec4 d;
    f32 inv, len;

    d.x = tgt[0] - o->model->pos[0];
    d.y = 0.0f;
    d.z = tgt[2] - o->model->pos[2];
    d.w = 0.0f;
    inv = InvSqrt(VuVecDot(&d, &d));
    len = sqrtf(VuVecDot(&d, &d));
    if ((f32)n < len) {
        o->speed = n;
        o->vector[0] = d.x * inv * n * k;
        o->vector[1] = d.y * inv * n * k;
        o->vector[2] = d.z * inv * n * k;
        return 1;
    }
    o->speed = len;
    o->vector[0] = d.x * k;
    o->vector[1] = d.y * k;
    o->vector[2] = d.z * k;
    return 0;
}

/* Picks the nearest of an object's six places, or the farthest. */
s32 ChrTenantFindAreaPoint(TenantChr *o, f32 *out, s8 far) {
    f32 v[3];
    f32 best = 0.0f;
    s32 found, i;

    if (!far) {
        best = 65535.0f;
    }
    found = -1;
    for (i = 0; i < 6; i++) {
        f32 dx, dy, dz, dist;

        v[0] = o->areas[0]->points[i][0];
        v[1] = o->areas[0]->points[i][1];
        v[2] = o->areas[0]->points[i][2];
        if (v[0] == 0.0f && v[1] == 0.0f && v[2] == 0.0f) {
            continue;
        }
        dx = __builtin_fabsf(v[0] - o->model->pos[0]);
        dy = __builtin_fabsf(v[1] - o->model->pos[1]);
        dz = __builtin_fabsf(v[2] - o->model->pos[2]);
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (!far) {
            if (dist < best) {
                best = dist;
                found = i;
            }
        } else if (best < dist) {
            best = dist;
            found = i;
        }
    }
    if (found != -1) {
        out[0] = o->areas[0]->points[found][0];
        out[1] = o->areas[0]->points[found][1];
        out[2] = o->areas[0]->points[found][2];
        return found + 1;
    }
    ChrTenantAreaGetPoint(o, 0, out);
    return 0;
}

/* Turns an object to face away from the leader. */
void ChrTurnToPlayer(TenantChr *o) {
    Vec4Array d;
    FieldActorModel *p = PartyMemberGet(0)->model;
    f32 len;
    s32 a;

    d[0] = p->pos[0] - o->model->pos[0];
    d[1] = p->pos[1] - o->model->pos[1];
    d[2] = p->pos[2] - o->model->pos[2];
    len = njInnerProduct(d, d);
    len = njSqrt(len);
    if (len > 0.0f) {
        a = (s32)((double)asinf(d[0] / len) * 65536.0 / 6.283184);
        if (d[2] < 0.0f) {
            a = 0x8000 - a;
        }
    }
    o->dir = (u16)(a - 0x8000);
}

/* Turns the leader towards a place and walks there when it is far enough. */
s32 ChrTalkApproach(f32 *to) {
    Vec4 d;
    FieldActor *c = PartyMemberGet(0);
    f32 ax, az, dist, len;
    s32 angle;

    d.x = to[0] - c->model->pos[0];
    ax = d.x * d.x;
    d.y = to[1] - c->model->pos[1];
    d.z = to[2] - c->model->pos[2];
    az = d.z * d.z;
    dist = njSqrt(ax + az);
    len = (*(f32 (**)(Vec4 *, Vec4 *))njInnerProductSlot)(&d, &d);
    len = njSqrt(len);
    if (len > 0.0f) {
        angle = (double)asinf(d.x / len) * 65536.0 / 6.283184;
        if (d.z < 0.0f) {
            angle = 0x8000 - angle;
        }
    }
    c->direction = (angle - 0x8000) & 0xFFFF;
    if ((gMsgState & 0xF000) != 0x5000) {
        if (100.0f < dist && !(c->status2 & 2)) {
            ChrMoveTowardPos(c, to, 10, 1);
            return 1;
        }
    }
    return 0;
}

/* Walks the leader up to the tenant. */
s32 ChrTalkApproachTenant(TenantChr *c) {
    s32 room[4]; /* matching quirk: the frame has room for them */

    return ChrTalkApproach(c->model->pos);
}
