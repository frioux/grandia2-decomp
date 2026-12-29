#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

/* Picks the angle to walk at, going round the units in the way. */

typedef struct {
    u8 hit[12];
    u8 pad[8];
} Marks00129A08;

typedef struct {
    Marks00129A08 marks;        /* +0x0 */
    Marks00129A08 saved;        /* +0x14 */
    f32 x;                      /* +0x28 */
    f32 z;                      /* +0x2C */
    f32 radius;                 /* +0x30 */
    s32 angle;                  /* +0x34 */
    s32 left;                   /* +0x38 */
    s32 right;                  /* +0x3C */
} Sweep00129A08;

typedef struct {
    f32 x0, z0, x1, z1;
} Segment00129A08;

typedef struct {
    f32 unk0, unk4, x, z;
} Point00129A08;

typedef struct {
    f32 x, z, radius;
} Circle00129A08;

typedef struct {
    s32 id;                     /* +0x0 */
    u8 pad4[0x44];
    s32 state;                  /* +0x48 */
    u8 pad4C[0x18];
    s32 flags;                  /* +0x64 */
    u8 pad68[8];
    f32 radius;                 /* +0x70 */
    u8 pad74[0xC];
    f32 x, y, z;                /* +0x80 */
    u8 pad8C[0x1C];
    s32 yaw;                    /* +0xA8 */
    u8 padAC[0x1A8];
} Unit00129A08;

extern Unit00129A08 D_00161B18_[] asm("btlUnits");
extern s32 BtlCircleSegIntersect(Point00129A08 *, Circle00129A08 *, Segment00129A08 *);
extern void BtlPathMarkBlockedSide(Sweep00129A08 *, s32, s32);

#define DIST(ax, az, bx, bz) njSqrt(((ax) - (bx)) * ((ax) - (bx)) + ((az) - (bz)) * ((az) - (bz)))

s32 BtlPathAvoidHeading(Unit00129A08 *unit, Vec3f *target, f32 reach, s32 mode) {
    Sweep00129A08 sweep;
    Sweep00129A08 *p = &sweep;
    Segment00129A08 seg;
    Point00129A08 point;
    Circle00129A08 circle;
    Unit00129A08 *other;
    f32 best;
    f32 d;
    s32 nearest = 20;
    s32 i;
    s32 result;
    s32 a;
    s32 b;
    s32 value;

    p->angle = (s32) (atan2f(target->x - unit->x, target->z - unit->z) * 65536.0 / 6.283184) & 0xFFFF;
    if (((f32 (*)(f32)) *(s32 *) njSqrtSlot)((target->x - unit->x) * (target->x - unit->x) + (target->z - unit->z) * (target->z - unit->z)) <= reach) {
        return p->angle + 0x40000;
    }
    p->x = unit->x;
    p->z = unit->z;
    p->radius = unit->radius;
    p->right = 0x10000;
    p->left = 0;
    {
        u8 *mark = p->marks.hit;

        value = (mode >> 1) & 1;
        for (i = 0; i < 12; i++) {
            *mark++ = value;
        }
        value = 0;
        for (i = 0; i < 8; i++) {
            *mark++ = value;
        }
    }
    p->marks.hit[unit->id] = 0;
    seg.x0 = p->x;
    seg.z0 = p->z;
    seg.x1 = target->x;
    seg.z1 = target->z;
    best = 99999.9f;
    for (i = 0, other = D_00161B18_; i < 12; i++, other++) {
        if (other->state >= 2 && !(other->flags & 4) && p->marks.hit[i] != 0) {
            if (DIST(other->x, other->z, p->x, p->z) <= other->radius + p->radius) {
                p->marks.hit[i] = 2;
            }
            circle.x = other->x;
            circle.z = other->z;
            circle.radius = other->radius + p->radius;
            result = BtlCircleSegIntersect(&point, &circle, &seg);
            if (result == 1) {
                p->marks.hit[i] = 0;
            } else if (result > 0) {
              if (result < 4) {
                if (DIST(point.x, point.z, target->x, target->z) <= reach) {
                    p->marks.hit[i] = 0;
                } else if (DIST(point.x, point.z, p->x, p->z) < best) {
                    nearest = i;
                    best = DIST(point.x, point.z, p->x, p->z);
                }
              }
            }
        } else {
            p->marks.hit[i] = 0;
        }
    }
    if (nearest >= 20) {
        return p->angle;
    }
    {
        u8 *src = (u8 *) &p->marks;
        u8 *dst = (u8 *) &p->saved;

        for (i = 0; i < 20; i++) {
            *dst++ = *src++;
        }
    }
    if (nearest < 12) {
        BtlPathMarkBlockedSide(p, nearest, 0);
    }
    {
        u8 *src = (u8 *) &p->saved;
        u8 *dst = (u8 *) &p->marks;

        for (i = 0; i < 20; i++) {
            *dst++ = *src++;
        }
    }
    if (nearest < 12) {
        BtlPathMarkBlockedSide(p, nearest, 1);
    }
    if (p->left > 0x8000) {
        if (p->right <= 0x7FFF) {
            return (p->angle + 0x10000);
        }
        return (p->angle + p->right - 0x1000) & 0xFFFF;
    }
    if (p->right <= 0x7FFF) {
        return (p->angle + p->left + 0x1000) & 0xFFFF;
    }
    if (njSqrt(unit->x * unit->x + unit->z * unit->z) + unit->radius > 810.0f) {
        if (p->left < 0x10000 - p->right) {
            return (p->angle + p->left + 0x1000) & 0xFFFF;
        }
        return (p->angle + p->right - 0x1000) & 0xFFFF;
    }
    a = (p->angle + p->left - unit->yaw) & 0xFFFF;
    if (a > 0x8000) {
        a = 0x10000 - a;
    }
    b = (p->angle + p->right - unit->yaw) & 0xFFFF;
    if (b > 0x8000) {
        b = 0x10000 - b;
    }
    if (a < b) {
        return (p->angle + p->left + 0x1000) & 0xFFFF;
    }
    return (p->angle + p->right - 0x1000) & 0xFFFF;
}
