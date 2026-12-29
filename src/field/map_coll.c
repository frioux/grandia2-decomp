/* The map's collision: its own vector helpers, the grid of polygons, walls and ground height. */
#include "common.h"
#include "field_vec.h"
#include "slots.h"
#include "field_mapwall.h"
#include "field_evtarea.h"

#define ABS(x) __builtin_fabsf(x)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 kind;
    Vec3 p0;
    Vec3 e1;
    Vec3 e2;
    Vec3 n;
    f32 unk34;
    s32 pad38;
    s32 attr;
} Tri;

typedef struct {
    u8 *verts;
    s16 *cmds;
} Geo;

typedef struct {
    u8 unk0[0x8];
    Geo *geo;
} Obj;

/* the bounding sphere of a model */
typedef struct {
    s32 active;
    u8 unk4[0x4];
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
} Body;

/* a node of a model's tree, as the collision sees it */
typedef struct Figure {
    u8 unk0[0x8];
    Body *body;
    u8 unkC[0x24];
    struct Figure *child;
    struct Figure *next;
    u8 unk38[0x2];
    u16 flags;
} Figure;

/* the nodes that reach one cell of the grid */
typedef struct Cell {
    s32 count;
    struct Cell *next;
    Figure *items[22];
} Cell;

typedef struct {
    s32 count;
    f32 x;
    f32 z;
    f32 reach;
    Vec3 points[1];
} Border;

typedef struct {
    Vec3 *p0;
    Vec3 *p1;
    f32 dx;
    f32 dz;
    f32 len;
} Wall;

typedef struct {
    s32 kind;
    f32 dist;
    Wall wall;
} Near;

typedef struct {
    s32 count;
    Near items[1];
} NearList;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 r;
} Circle;

typedef struct {
    s32 type;
    s32 pad4;
    Circle c;
    s32 pad18;
} HitShape;

typedef struct {
    s32 count;
    HitShape shapes[1];
} HitList;

typedef struct {
    u8 unk0[0x8];
    f32 pos[3];
} Model;

typedef struct {
    u8 unk0[0x7];
    u8 flags;
    u8 unk8[0x4];
    Model *parent;
    u8 unk10[0x4];
    f32 x;
    f32 y;
    f32 z;
    u8 unk20[0xC];
    f32 offset[3];
    s32 rx;
    s32 ry;
    s32 rz;
    f32 size[3];
    u8 unk50[0x4];
    f32 scale[3];
} Box;

typedef struct {
    s32 count;
    EvtArea *items[1];
} EvtAreaList;

/* the polygons of the last search */
typedef struct {
    s32 count;
    Tri items[1];
} TriList;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) VuVec4;

extern s32 gMapCollFlags;
extern Cell *(*gMapPolyGrid)[18][18];
extern s32 gMapPolyGridPoolBase;
extern u32 gMapPolyGridPoolTop;
extern u32 gMapPolyGridPoolEnd;
extern TriList *gMapPolyList;
extern Tri *gMapPolyBoxTriangle;
s32 MapPolyBoundsTouchSphere(Vec4 *, Tri *, f32);
s32 MapPolyPlaneTouchSphere(Vec4 *, Tri *, f32);
extern NearList *mapBorderHitList;
s32 MapWallGetCount(void);
MapWall *MapWallGet(s32 index);
extern Vec4 gMapPolyBoxPoints[];
extern Vec4 gMapPolyBoxCorners[];
void MtxSetTranslationVec(f32 *);
void MtxRotateXYZ(s32, s32, s32);
void MtxTransScale(f32, f32, f32);
void MtxTransformFull(Vec4 *, Vec4 *);
extern EvtAreaList *gEvtAreaNearList;
void DbgDrawSphere(void *, s32, f32);
void DbgDrawTriangle(Vec3 *, Vec4 *, Vec4 *, u32);
extern u8 *gFieldWorkBuffer;
s32 MapPolyHitTest(VuVec4 *, VuVec4 *, f32, Tri *);
f32 MapPolyHeightAt(VuVec4 *, Tri *);
extern s32 gMapSphereHitMask;
extern s32 mapPolyHitFlags;
void *MapCollSlideChrs(Vec4 *, Vec4 *, f32);
s32 MapBorderSlide(Vec4 *, Vec4 *, f32);
void *MapCollSlideHtas(Vec4 *, Vec4 *, f32);
void *MapPolyResolve(Vec4 *, Vec4 *, f32);

s32 CollTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirColl(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirColl(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirColl(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirColl(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterDirColl(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirColl(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecAddPointColl(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSubPointColl(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWColl(f32 *v) {
    f32 x = (s32)v[0];

    v[0] = -v[3];
    v[3] = x;
}

void VecScaleColl(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecMidColl(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

/* 1 / sqrt */
void VecAddColl(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

/* 1 / sqrt */
void VecSubColl(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

/* 1 / sqrt */
void VecMulColl(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Coll(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecCopyColl(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterColl(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeColl(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecCrossColl(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotColl(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisColl(f32 *in, f32 *out) {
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

void MapCollSetFlags(s32 value) {
    gMapCollFlags = value;
}

/* Divides the work memory of the map's grids and returns its end. */
s32 MapPolyGridMemInit(s32 work) {
    gMapPolyGrid = work;
    work += 0x5C00;
    gMapPolyGridPoolBase = work;
    gMapPolyGridPoolTop = work;
    work += 0x40000;
    gMapPolyGridPoolEnd = work;
    return work;
}

void MapPolyGridClear(void) {
    s32 i;
    s32 *p = gMapPolyGrid;

    for (i = 0; i < 0x16C8; i++) {
        *p++ = 0;
    }
    gMapPolyGridPoolTop = gMapPolyGridPoolBase;
}

s32 MapPolyGridAlloc(void) {
    u32 p = gMapPolyGridPoolTop;
    u32 n = p + 0x60;
    if (n >= gMapPolyGridPoolEnd) {
        return 0;
    }
    gMapPolyGridPoolTop = n;
    return p;
}

/* Files the nodes of a tree under the cells of the map's grid that their
 * spheres reach. */
void MapPolyGridAddModel(Figure *n) {
    Vec4 at, d;
    f32 x, y, z, r, reach;
    s32 x0, x1, y0, y1, z0, z1, cr, cx, cy, cz;
    s32 i, j, k;
    Cell **cell;
    Cell *c, *next;

    do {
        if (n->body != 0) {
            x = n->body->x;
            y = n->body->y;
            z = n->body->z;
            r = n->body->radius;
            reach = r + 866.03f;
            n->flags |= 1;
            cx = (s32)((x + 9000.0f) * 0.001f);
            cy = (s32)((y + 9000.0f) * 0.001f);
            cz = (s32)((z + 9000.0f) * 0.001f);
            cr = (s32)(r * 0.001f) + 1;
            reach *= reach;
            x0 = cx - cr;
            y0 = cy - cr;
            z0 = cz - cr;
            x1 = cx + cr;
            y1 = cy + cr;
            z1 = cz + cr;
            if (x0 < 0) {
                x0 = 0;
            }
            if (x1 > 17) {
                x1 = 17;
            }
            if (y0 < 0) {
                y0 = 0;
            }
            if (y1 > 17) {
                y1 = 17;
            }
            if (z0 < 0) {
                z0 = 0;
            }
            if (z1 > 17) {
                z1 = 17;
            }
            for (i = x0; i <= x1; i++) {
                for (j = y0; j <= y1; j++) {
                    for (k = z0; k <= z1; k++) {
                        at.x = i * 1000.0f + 500.0f - 9000.0f;
                        at.y = j * 1000.0f + 500.0f - 9000.0f;
                        at.z = k * 1000.0f + 500.0f - 9000.0f;
                        cell = &gMapPolyGrid[i][j][k];
                        d.x = at.x - x;
                        d.y = at.y - y;
                        d.z = at.z - z;
                        d.w = 0;
                        if (reach < VuVecDot(&d, &d)) {
                            continue;
                        }
                        next = *cell;
                        if (next == 0) {
                            next = MapPolyGridAlloc();
                            *cell = next;
                            if (next == 0) {
                                return;
                            }
                            c = next;
                            c->count = 1;
                            c->next = 0;
                            c->items[0] = n;
                        } else {
                            c = next;
                            while (c->next != 0) {
                                c = c->next;
                            }
                            if (c->count >= 22) {
                                next = MapPolyGridAlloc();
                                c->next = next;
                                if (next == 0) {
                                    return;
                                }
                                c = next;
                                c->count = 1;
                                c->next = 0;
                                c->items[0] = n;
                            } else {
                                c->items[c->count++] = n;
                            }
                        }
                    }
                }
            }
        }
        if (n->child != 0) {
            MapPolyGridAddModel(n->child);
        }
        n = n->next;
    } while (n != 0);
}

void MapPolyAdd(Tri *e) {
    Tri *d = &gMapPolyList->items[gMapPolyList->count];

    *d = *e;
    gMapPolyList->count++;
}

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

/* Tries a sphere against the figures filed around its place. */
s32 MapCollCellAt(f32 *pos, f32 r) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];
    Cell *cell;
    double a;
    s32 unused[4]; /* the frame has room for it */

    a = x;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    if (a > 9000.0) {
        return 0;
    }
    a = y;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    if (a > 9000.0) {
        return 0;
    }
    a = z;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    if (a > 9000.0) {
        return 0;
    }
    cell = gMapPolyGrid[(s32)((x + 9000.0f) * 0.001f)][(s32)((y + 9000.0f) * 0.001f)]
                        [(s32)((z + 9000.0f) * 0.001f)];
    if (cell == 0) {
        return -1;
    }
    for (; cell != 0; cell = cell->next) {
        Figure **p = cell->items;
        Figure **end = p + cell->count;

        while (p < end) {
            Figure *f = *p++;

            if (f->flags & 1) {
                Body *b = f->body;

                if (b != 0 && b->active != 0) {
                    f32 dx = b->x - x;
                    f32 dy = b->y - y;
                    f32 d = dx * dx + dy * dy + (b->z - z) * (b->z - z);
                    f32 reach = b->radius + r;

                    if (!(reach * reach + r < d)) {
                        MapCollFigureGather(f, pos, r);
                    }
                }
            }
        }
    }
}

/* Files the sides of a border that a circle reaches. */
void MapWallSlideCylinder(Border *b, Vec3 *pos, f32 r) {
    Vec3 *p1 = b->points;
    Vec3 *p;
    f32 t, z;
    s32 i;
    f32 dx, dz, away;

    p = pos;
    dx = b->x;
    dz = b->z;
    t = p->x;
    z = p->z;
    t -= dx;
    dz = z - dz;
    away = sqrtf(t * t + dz * dz);

    if (b->reach + r < away) {
        return;
    }
    for (i = 1; i < b->count; i++) {
        Vec3 *p0 = p1;
        f32 qx, qz, ex, ez, len, inv, d, along;

        p1 = &b->points[i];
        p = p0;
        t = p->x;
        z = p->z;
        p = pos;
        qx = p->x;
        qz = p->z;
        qx -= t;
        qz -= z;
        p = p1;
        ex = p->x;
        ez = p->z;
        ex -= t;
        ez -= z;
        t = ex * ex + ez * ez;

        if (t < 1.0f) {
            continue;
        }
        len = sqrtf(t);
        inv = 1.0f / len;
        t = -ez;
        d = __builtin_fabsf((t * qx + ex * qz) * inv);
        if (!(d <= r)) {
            continue;
        }
        along = (qx * ex + qz * ez) * inv;
        if (len < along) {
            qx -= ex;
            qz -= ez;
            away = sqrtf(qx * qx + qz * qz);
            if (r < away) {
                continue;
            }
            d = __builtin_fabsf(away);
        } else if (along < 0.0f) {
            away = sqrtf(qx * qx + qz * qz);
            if (r < away) {
                continue;
            }
            d = __builtin_fabsf(away);
        }
        {
            Near *n = &mapBorderHitList->items[mapBorderHitList->count];
            Wall *w = &n->wall;

            n->kind = 1;
            n->dist = d;
            w->p0 = p0;
            mapBorderHitList->count++;
            w->len = len;
            w->dx = ex * inv;
            w->dz = ez * inv;
            w->p1 = p1;
        }
    }
}

void MapWallSlideSegment(Circle *c, f32 *pos, f32 r) {
    f32 y = c->y;
    f32 z = c->z;
    f32 x = c->x;
    f32 cr = c->r;
    f32 dx = pos[0] - x;
    f32 dz = pos[2] - z;
    f32 sum = cr + r;
    if (dx * dx + dz * dz < sum * sum) {
        HitList *list = (HitList *)mapBorderHitList;
        s32 n = list->count;
        HitShape *s = &list->shapes[n];
        Circle *to = &s->c;
        s->type = 2;
        to->x = x;
        to->y = y;
        to->z = z;
        to->r = cr;
        list->count = n + 1;
    }
}

s32 MapWallSlide(s32 arg0, f32 r) {
    s32 count = MapWallGetCount();
    s32 i;

    for (i = 0; i < count; i++) {
        MapWall *wall = MapWallGet(i);

        if (wall->count == 1) {
            MapWallSlideCylinder(&wall->radius, arg0, r);
        } else if (wall->count == 2) {
            MapWallSlideSegment(&wall->radius, arg0, r);
        }
    }
}

/* Adds the triangle of three of the collected points to the list. */
void MapPolyAddTriangle(s32 attr, s32 a, s32 b, s32 c) {
    f32 *p;
    f32 *d;
    f32 x, y, z, ax, ay, az, bx, by, bz, nx, ny, nz, s;

    p = &gMapPolyBoxPoints[a].x;
    x = *p++;
    y = *p++;
    z = *p;
    d = &gMapPolyBoxTriangle->p0.x;
    *d++ = x;
    *d++ = y;
    *d = z;
    p = &gMapPolyBoxPoints[b].x;
    ax = *p++ - x;
    ay = *p++ - y;
    az = *p - z;
    d = &gMapPolyBoxTriangle->e1.x;
    *d++ = ax;
    *d++ = ay;
    *d = az;
    p = &gMapPolyBoxPoints[c].x;
    bx = *p++ - x;
    by = *p++ - y;
    bz = *p - z;
    d = &gMapPolyBoxTriangle->e2.x;
    *d++ = bx;
    *d++ = by;
    *d = bz;
    nx = ay * bz - az * by;
    ny = az * bx - ax * bz;
    nz = ax * by - ay * bx;
    gMapPolyBoxTriangle->attr = attr;
    s = InvSqrt(nx * nx + ny * ny + nz * nz);
    d = &gMapPolyBoxTriangle->n.x;
    nx *= s;
    ny *= s;
    nz *= s;
    *d++ = nx;
    *d++ = ny;
    *d = nz;
    MapPolyAdd(gMapPolyBoxTriangle);
}

static inline void Scale(f32 *size, f32 x, f32 y, f32 z) {
    MtxTransScale(size[0] * x, size[1] * y, size[2] * z);
}

/* Adds the twelve triangles of a box's sides. */
void MapPolyAddBox(Box *o) {
    Vec4 pos;
    s8 flags;
    f32 x, y, z;
    Model *m;
    Vec4 *src, *dst;

    flags = o->flags;
    (*(void (**)(void))njPushMatrixExSlot)();
    m = o->parent;
    x = o->x;
    y = o->y;
    z = o->z;
    if (m != 0) {
        x += m->pos[0];
        y += m->pos[1];
        z += m->pos[2];
    }
    pos.x = x;
    pos.y = y;
    pos.z = z;
    njUnitMatrix(0);
    MtxSetTranslationVec(&pos.x);
    if (flags & 4) {
        MtxRotateXYZ(o->rx, o->ry, o->rz);
        MtxSetTranslationVec(o->offset);
    }
    {
        f32 sx = o->scale[0];
        f32 sy = o->scale[1];
        f32 sz = o->scale[2];

        MtxTransScale(o->size[0] * sx, o->size[1] * sy, o->size[2] * sz);
    }
    src = gMapPolyBoxCorners;
    dst = gMapPolyBoxPoints;
    MtxTransformFull(src, dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(src + 1, dst + 1);
    MapPolyAddTriangle(o, 0, 1, 2);
    MapPolyAddTriangle(o, 3, 2, 1);
    MapPolyAddTriangle(o, 4, 5, 0);
    MapPolyAddTriangle(o, 1, 0, 5);
    MapPolyAddTriangle(o, 0, 2, 4);
    MapPolyAddTriangle(o, 6, 4, 2);
    MapPolyAddTriangle(o, 1, 5, 3);
    MapPolyAddTriangle(o, 7, 3, 5);
    MapPolyAddTriangle(o, 2, 3, 6);
    MapPolyAddTriangle(o, 7, 6, 3);
    MapPolyAddTriangle(o, 6, 7, 4);
    MapPolyAddTriangle(o, 5, 4, 7);
    njPopMatrixEx();
}

/* Lists the areas of target 2 whose sphere reaches `pos`. */
void EvtAreaGatherNear(f32 *pos, f32 r) {
    Vec4 at, ofs;
    f32 x, y, z, dx, dy, dz, d, radius;
    f32 scale;
    s32 i;
    s32 k;
    s32 n;

    n = EvtAreaGetCount();
    (*(void (**)(void))njPushMatrixExSlot)();
    for (i = 0; i < n; i++) {
        EvtArea *a = EvtAreaGet(i);

        if (a->target == 2 && (a->flags & 1)) {
            x = a->pos[0];
            y = a->pos[1];
            z = a->pos[2];
            /* matching quirk: both arms are the same; the test of n keeps it
               in its register */
            if (a->link != 0) {
                if (pos || n) {
                    x += a->link->pos[0];
                    y += a->link->pos[1];
                    z += a->link->pos[2];
                } else {
                    x += a->link->pos[0];
                    y += a->link->pos[1];
                    z += a->link->pos[2];
                }
            }
            if (a->flags & 4) {
                at.x = x;
                at.y = y;
                at.z = z;
                {
                    f32 *from;

                    ofs.x = (from = a->ofs)[0];
                    ofs.y = a->ofs[1];
                    ofs.z = a->ofs[2];
                }
                ofs.w = 1.0f;
                njUnitMatrix(0);
                MtxSetTranslationVec(&at.x);
                MtxRotateXYZ(a->rot[0], a->rot[1], a->rot[2]);
                MtxTransformFull(&ofs, &ofs);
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
                f32 *p = a->scale;

                scale = 0.0f;
                for (k = 0; k < 3; k++) {
                    f32 v = *p++;

                    if (scale < v) {
                        scale = v;
                    }
                }
                radius *= scale;
            }
            if (d < r + radius) {
                EvtAreaList *l = gEvtAreaNearList;
                s32 c = l->count;

                k = c;
                l->count = k + 1;
                l->items[k] = a;
            }
        }
    }
    njPopMatrixEx();
    NO_TAIL_CALL();
}

/* Debug drawing of the listed triangles and three lines. */
void MapPolyDebugDraw(void *a, f32 la, void *b, void *c, f32 lb) {
    s32 i;
    s32 n = gMapPolyList->count;

    for (i = 0; i < n; i++) {
        Tri *t = &gMapPolyList->items[i];
        Vec4 u, v;

        u.x = t->p0.x + t->e1.x;
        u.y = t->p0.y + t->e1.y;
        u.z = t->p0.z + t->e1.z;
        v.x = t->p0.x + t->e2.x;
        v.y = t->p0.y + t->e2.y;
        v.z = t->p0.z + t->e2.z;
        DbgDrawTriangle(&t->p0, &u, &v, 0xFF606060);
    }
    DbgDrawSphere(a, 0xFFC00000, la);
    DbgDrawSphere(b, 0xFF00C0C0, lb);
    DbgDrawSphere(c, 0xFF0000C0, lb);
}

/* The height of the floor under a place. */
f32 MapPolyGroundHeight(VuVec4 *pos) {
    VuVec4 half, from, to, step, down;
    f32 height = -32768.0f;
    f32 one = 1.0f;
    f32 r, zero;
    s32 i, n;

    if (18000.0f < __builtin_fabsf(pos->x)) {
        return 0.0f;
    }
    if (18000.0f < __builtin_fabsf(pos->y)) {
        return 0.0f;
    }
    if (18000.0f < __builtin_fabsf(pos->z)) {
        return 0.0f;
    }
    zero = 0.0f;
    down.w = zero;
    down.z = zero;
    down.x = zero;
    down.y = -50.0f;
    VecCopyColl(&from, pos);
    from.w = zero;
    VecCopyColl(&half, &down);
    VecScale3Coll(&half, 0.5f);
    VecAddColl(&half, &half, pos);
    half.w = zero;
    VecCopyColl(&to, pos);
    VecAddColl(&to, &to, &down);
    to.w = one;
    VecCopyColl(&step, &down);
    step.w = zero;
    r = sqrtf(down.x * down.x + down.y * down.y + down.z * down.z) * 0.5f + one;
    gMapPolyList = (TriList *)(gFieldWorkBuffer + 0x4000);
    mapBorderHitList = (NearList *)(gFieldWorkBuffer + 0x14000);
    gEvtAreaNearList = (EvtAreaList *)(gFieldWorkBuffer + 0x24000);
    *(s32 *)mapBorderHitList = 0;
    MapWallSlide(&half, r);
    *(s32 *)gMapPolyList = 0;
    MapCollCellAt(&half, r);
    n = gMapPolyList->count;
    for (i = 0; i < n; i++) {
        Tri *t = &gMapPolyList->items[i];

        if (MapPolyHitTest(&from, &step, 10.0f, t)) {
            f32 h = MapPolyHeightAt(&to, t);

            if (height <= h) {
                height = h;
            }
        }
    }
    return height;
}

void *MapCollMove(f32 *pos, f32 *move, f32 r) {
    Vec4 mid;
    Vec4 from;
    Vec4 to;
    Vec4 step;
    s32 count;
    s32 done;
    void *ground;
    void *v;
    f32 y;
    f32 reach;
    f32 *p;
    f32 sx;
    f32 sy;
    f32 sz;
    Vec4 unused[2];

    ground = 0;
    mapPolyHitFlags = 0;
    if (((__builtin_fabsf(pos[0]) > 18000.0f) || (__builtin_fabsf(pos[1]) > 18000.0f)) || (__builtin_fabsf(pos[2]) > 18000.0f)) {
        return 0;
    }
    VecCopyColl(&from, pos);
    from.w = 0;
    VecCopyColl(&mid, move);
    VecScale3Coll(&mid, 0.5f);
    VecAddColl(&mid, &mid, pos);
    mid.w = 0;
    VecCopyColl(&to, pos);
    VecAddColl(&to, &to, move);
    to.w = 1.0f;
    VecCopyColl(&step, move);
    step.w = 0;
    p = move;
    sx = *p++;
    sy = *p++;
    sz = *p;
    reach = sqrtf(sx * sx + sy * sy + sz * sz) * 0.5f + r;
    gMapPolyList = (TriList *)(gFieldWorkBuffer + 0x4000);
    mapBorderHitList = (NearList *)(gFieldWorkBuffer + 0x14000);
    gEvtAreaNearList = (EvtAreaList *)(gFieldWorkBuffer + 0x24000);
    *(s32 *)mapBorderHitList = 0;
    MapWallSlide(&mid, reach);
    *(s32 *)gMapPolyList = 0;
    MapCollCellAt(&mid, reach);
    gEvtAreaNearList->count = 0;
    EvtAreaGatherNear(&mid, reach);
    mapPolyHitFlags = 0;
    if (gMapCollFlags != 0) {
        MapPolyDebugDraw(&mid, reach, &from, &to, r);
    }
    /* matching quirk: the resets are a block of their own */
    do {
        done = 0;
        count = 0;
    } while (0);
    if (gMapSphereHitMask & 4) {
        count = MapCollSlideChrs(&step, &from, r) != 0;
    }
    if ((gMapSphereHitMask & 2) && MapBorderSlide(&step, &from, r)) {
        count++;
    }
    if (gMapSphereHitMask & 1) {
        v = MapCollSlideHtas(&step, &from, r);
        if (v != 0) {
            y = step.y;
            ground = v;
            done = 1;
            count++;
        }
        if (gMapSphereHitMask & 1) {
            v = MapPolyResolve(&step, &from, r);
            if (v != 0) {
                if (done == 1 && step.y < y) {
                    step.y = y;
                } else {
                    ground = v;
                }
            }
        }
    }
    if (gMapSphereHitMask & 2) {
        MapBorderSlide(&step, &from, r);
    }
    p = move;
    sx = *p++;
    sy = *p++;
    sz = *p;
    if (count >= 2 && sqrtf(sx * sx + sz * sz) < 1.0f) {
        p = move;
        *p++ = 0;
        *p++ = 0;
        *p = 0;
        return ground;
    }
    p = move;
    *p++ = step.x;
    *p++ = step.y;
    *p = step.z;
    return ground;
}

/* Fits a move by v from pos to the floor under it. */
s32 MapSphereMoveByHeight(VuVec4 *pos, VuVec4 *v) {
    VuVec4 half, from, to, step;
    s32 i, n;
    u8 *work;
    s32 unused[8]; /* the frame has room for it */

    sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (18000.0f < ABS(pos->x) || 18000.0f < ABS(pos->y) || 18000.0f < ABS(pos->z)) {
        v->x = 0.0f - from.x;
        v->y = 0.0f - from.y;
        v->z = 0.0f - from.z;
        return 0;
    }
    VecCopyColl(&from, pos);
    from.w = 0.0f;
    VecCopyColl(&half, v);
    VecScale3Coll(&half, 0.5f);
    VecAddColl(&half, &half, pos);
    half.w = 0.0f;
    VecCopyColl(&to, pos);
    VecAddColl(&to, &to, v);
    to.w = 1.0f;
    VecCopyColl(&step, v);
    step.w = 0.0f;
    work = gFieldWorkBuffer;
    work += 0x4000;
    gMapPolyList = (TriList *)work;
    gMapPolyList->count = 0;
    MapCollCellAt(&half, 100.0f);
    mapPolyHitFlags = 0;
    if (gMapSphereHitMask & 1) {
        n = gMapPolyList->count;
        for (i = 0; i < n; i++) {
            Tri *t = &gMapPolyList->items[i];

            if (MapPolyHitTest(&from, &step, 10.0f, t)) {
                f32 h = MapPolyHeightAt(&to, t);

                if (ABS(h - to.y) < 0.01f) {
                    v->y = 0.0f;
                } else {
                    v->y = h - from.y;
                }
                return;
            }
        }
        v->y = 0.0f - from.y;
    }
}
