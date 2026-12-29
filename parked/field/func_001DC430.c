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
s32 func_001DF0C8(Vec4 *, Tri *, f32);
s32 func_001DF268(Vec4 *, Tri *, f32);

/* score about 5100. The choice of the words to skip is made with conditional
 * moves on the disc, and the registers differ from there on. */

/* Adds the triangles of a model's strips that a sphere above pos reaches. */
void MapCollFigureGather(Obj *o, f32 *pos, f32 r) {
    Vec4 at;
    s32 skip;
    s16 *end;
    s32 extra;
    u8 *verts;
    s16 *cmd;
    s32 stride;
    s32 type;

    verts = o->geo->verts;
    cmd = o->geo->cmds;
    stride = CollTypeSize(verts) >> 2;
    verts += 8;
    at.x = pos[0];
    at.y = pos[1] + r;
    at.z = pos[2];
    while ((type = *cmd++) != 0xFF) {
        type &= 0xFF;
        if (type < 8) {
        } else if (type < 0x10) {
            cmd++;
        } else if (type < 0x40) {
            cmd += *cmd + 1;
        } else {
            end = cmd + *cmd;
            cmd++;
            extra = *(u16 *)cmd >> 14;
            cmd++;
            if (type == 0x40) {
                skip = 0;
            }
            if (type == 0x41 || type == 0x42) {
                skip = 2;
            }
            while (cmd < end) {
                s32 count, i, j, k, step;
                f32 sign;
                f32 *p0, *p1, *p2;

                count = *cmd;
                step = skip + 1;
                if (count > 0) {
                    cmd++;
                    i = *cmd;
                    cmd += step;
                    j = *cmd;
                    cmd += step;
                    sign = 1.0f;
                    p0 = (f32 *)verts + stride * i;
                    p1 = (f32 *)verts + stride * j;
                } else {
                    cmd++;
                    i = *cmd;
                    count = -count;
                    cmd += step;
                    j = *cmd;
                    cmd += step;
                    sign = -1.0f;
                    p1 = (f32 *)verts + stride * i;
                    p0 = (f32 *)verts + stride * j;
                }
                p2 = (f32 *)verts + stride * *cmd;
                for (k = 2; k < count; k++) {
                    f32 x, y, z;

                    x = p0[0];
                    y = p0[1];
                    z = p0[2];
                    gMapPolyBoxTriangle->p0.z = z;
                    gMapPolyBoxTriangle->p0.x = x;
                    gMapPolyBoxTriangle->p0.y = y;
                    gMapPolyBoxTriangle->e1.x = p1[0] - x;
                    gMapPolyBoxTriangle->e1.y = p1[1] - y;
                    gMapPolyBoxTriangle->e1.z = p1[2] - z;
                    gMapPolyBoxTriangle->e2.x = p2[0] - x;
                    gMapPolyBoxTriangle->e2.y = p2[1] - y;
                    gMapPolyBoxTriangle->e2.z = p2[2] - z;
                    if (func_001DF0C8(&at, gMapPolyBoxTriangle, r) && func_001DF268(&at, gMapPolyBoxTriangle, r)) {
                        gMapPolyBoxTriangle->attr = (s32)o;
                        gMapPolyBoxTriangle->unk34 = 30.0f;
                        MapPolyAdd(gMapPolyBoxTriangle);
                    }
                    cmd += step + extra;
                    if (0.0f < sign) {
                        p0 = p2;
                        sign = -1.0f;
                    } else {
                        p1 = p2;
                        sign = 1.0f;
                    }
                    p2 = (f32 *)verts + stride * *cmd;
                }
            }
        }
    }
}
