#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad14[4];
    s32 heading;
    u8 pad1C[0x16];
    u16 flags;
    u8 pad34[4];
    u16 floor;
    u8 pad3A[0x26];
    f32 length;
} Model1D4B08;

typedef struct {
    u8 pad0[2];
    u8 speed;
    u8 pad3;
    u8 used;
    s8 gap;
    u8 pad6[2];
    Model1D4B08 *model;
    u8 padC[4];
} Link1D4B08;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u16 floor;
} Point1D4B08;

typedef struct Trail1D4B08 Trail1D4B08;

typedef struct {
    u8 pad0[7];
    s8 flags;
    u8 pad8[0xC];
    Link1D4B08 link[4];
    Trail1D4B08 *trail;
} Line1D4B08;

typedef struct {
    u8 pad0[0x4C];
    Line1D4B08 *line;
} Obj1D4B08;

extern Point1D4B08 *ChrTrailGet(Trail1D4B08 *trail, s32 index);
extern f32 ChrTrailSumDist(Trail1D4B08 *trail, s32 from, s32 to);
extern s32 FldDirXZToAngle(f32 x, f32 z);
extern void ObjMotionHoldEndTenantModel(Model1D4B08 *model);

/* move the followers of a line along its trail */
void ChrTenantUpdateChain(Obj1D4B08 *o) {
    Line1D4B08 *line = o->line;
    s32 held;
    s32 spring;
    Link1D4B08 *link = line->link;
    Trail1D4B08 *trail = line->trail;
    s32 started = 0;
    s32 at = 0;
    f32 prevHalf;
    f32 half;
    s32 i;

    {
        s32 flags = line->flags;

        held = flags & 8;
        spring = flags & 0x10;
    }
    for (i = 0; i < 4; link++, i++) {
        Model1D4B08 *m;
        s32 gap;

        if (link->used == 0) {
            continue;
        }
        m = link->model;
        if (!started) {
            ChrTrailGet(trail, at);
            started = 1;
            prevHalf = m->length * 0.5f;
            if (prevHalf > 200.0f) {
                prevHalf = 200.0f;
            }
            continue;
        }
        ChrTrailGet(trail, at + link->gap);
        half = m->length * 0.5f;
        if (half > 200.0f) {
            half = 200.0f;
        }
        if (!held) {
            if (m == 0) {
                at += 10;
                continue;
            }
            {
                s32 speed = link->speed;
                f32 d;
                f32 want;

                gap = link->gap;
                d = ChrTrailSumDist(trail, at, at + gap);
                want = prevHalf + half + 120.0f;
                ChrTrailSumDist(trail, at + gap - 1, at + gap);
                if (spring) {
                    if (d > want + 100.0f) {
                        speed = 1;
                    }
                    if (d < want - 100.0f) {
                        speed = 2;
                    }
                    if (__builtin_fabsf(d - want) < 30.0f) {
                        speed = 0;
                    }
                    if (speed == 1) {
                        gap--;
                    }
                    if (speed == 2) {
                        gap++;
                    }
                } else {
                    if (d > want + 100.0f) {
                        gap--;
                    }
                }
                link->speed = speed;
                if (gap < 0) {
                    gap = 0;
                }
                link->gap = gap;
            }
        } else {
            gap = link->gap;
        }
        at += gap;
        {
            Point1D4B08 *p = ChrTrailGet(trail, at);
            f32 dx = p->x - m->x;
            f32 dz = p->z - m->z;
            f32 dy;

            dy = p->y - m->y;
            m->floor = p->floor;
            if (sqrtf(dx * dx + dz * dz) >= 1.0f) {
                m->heading = (FldDirXZToAngle(dx, dz) - 0x8000) & 0xFFFF;
                m->flags &= 0xFEFF;
            }
            m->x += dx;
            m->y += dy;
            m->z += dz;
            ObjMotionHoldEndTenantModel(m);
        }
        prevHalf = half;
    }
}
