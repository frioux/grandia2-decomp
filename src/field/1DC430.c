#include "common.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Tri {
    s32 kind;
    Vec3 p0;
    Vec3 e1;
    Vec3 e2;
    Vec3 n;
    f32 unk34;
    s32 pad38;
    s32 attr;
} Tri;

typedef struct Geo {
    u8 *verts;
    s16 *cmds;
} Geo;

typedef struct Obj {
    u8 pad0[8];
    Geo *geo;
} Obj;

extern Tri *gMapPolyBoxTriangle;

s32 CollTypeSize(u8 *);
void MapPolyAdd(Tri *);
s32 MapPolyBoundsTouchSphere(Vec4 *, Tri *, f32);
s32 MapPolyPlaneTouchSphere(Vec4 *, Tri *, f32);

/* Adds the triangles of a model's strips that a sphere above pos reaches. */
void MapCollFigureGather(Obj *o, f32 *pos, f32 r) {
    Vec4 at;
    s32 skip;
    s16 *end;
    s32 extra;
    s32 step;
    f32 *verts;
    s16 *cmd;
    s32 stride;
    s32 type;
    s32 count, k, n;
    f32 sign;
    f32 *p0, *p1, *p2;
    f32 x, y, z;
    f32 *d;

    verts = (f32 *)o->geo->verts;
    cmd = o->geo->cmds;
    stride = CollTypeSize((u8 *)verts) >> 2;
    verts += 2;
    p2 = pos; /* matching quirk: p2 stands in for pos */
    {
        f32 ax = p2[0];
        f32 ay = p2[1] + r;
        f32 az = p2[2];

        at.x = ax;
        at.y = ay;
        at.z = az;
    }
    while ((type = *cmd++) != 0xFF) {
        type &= 0xFF;
        if (type < 8) {
            continue;
        }
        if (type < 0x10) {
            cmd++;
            continue;
        }
        if (type < 0x40) {
            cmd += *cmd + 1;
            continue;
        }
        n = *cmd++;
        end = cmd + n - 1;
        extra = *(u16 *)cmd++ >> 14;
        if (type == 0x40) {
            skip = 0;
        }
        if (type == 0x41 || type == 0x42) {
            skip = 2;
        }
        while (cmd < end) {
            n = *cmd;
            step = skip + 1;
            if (n > 0) {
                cmd++;
                count = n;
                p0 = verts + stride * *cmd;
                cmd += step;
                p1 = verts + stride * *cmd;
                cmd += step;
                sign = 1.0f;
            } else {
                cmd++;
                count = -n;
                p1 = verts + stride * *cmd;
                cmd += step;
                p0 = verts + stride * *cmd;
                cmd += step;
                sign = -1.0f;
            }
            p2 = verts + stride * *cmd;
            step += extra;
            for (k = 2; k < count; k++) {
                x = p0[0];
                y = p0[1];
                z = p0[2];
                d = &gMapPolyBoxTriangle->p0.x;
                *d++ = x;
                *d++ = y;
                *d = z;
                d = &gMapPolyBoxTriangle->e1.x;
                *d++ = p1[0] - x;
                *d++ = p1[1] - y;
                *d = p1[2] - z;
                d = &gMapPolyBoxTriangle->e2.x;
                *d++ = p2[0] - x;
                *d++ = p2[1] - y;
                *d = p2[2] - z;
                /* matching quirk: do ... while (0) */
                do {
                    if (MapPolyBoundsTouchSphere(&at, gMapPolyBoxTriangle, r) && MapPolyPlaneTouchSphere(&at, gMapPolyBoxTriangle, r)) {
                        gMapPolyBoxTriangle->attr = (s32)o;
                        gMapPolyBoxTriangle->unk34 = 30.0f;
                        MapPolyAdd(gMapPolyBoxTriangle);
                    }
                } while (0);
                if (0.0f < sign) {
                    p0 = p2;
                    sign = -1.0f;
                    cmd += step;
                    p2 = verts + stride * *cmd;
                } else {
                    p1 = p2;
                    sign = 1.0f;
                    cmd += step;
                    p2 = verts + stride * *cmd;
                }
            }
        }
    }
}
