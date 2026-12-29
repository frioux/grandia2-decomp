#include "common.h"
#include "field_evtarea.h"
#include "slots.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Box {
    u8 pad0[7];
    u8 flags;
    u8 pad8[4];
    Model *parent;
    u8 pad10[4];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 offset[3];
    s32 rx;
    s32 ry;
    s32 rz;
    f32 size[3];
    u8 pad50[4];
    f32 scale[3];
} Box;

extern Vec4 gMapPolyBoxCorners[];
extern Vec4 gMapPolyBoxPoints[];

void MtxSetTranslationVec(f32 *);
void MtxRotateXYZ(s32, s32, s32);
void MtxTransScale(f32, f32, f32);
void MtxTransformFull(Vec4 *, Vec4 *);
void MapPolyAddTriangle(Box *, s32, s32, s32);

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

typedef struct EvtAreaList {
    s32 count;
    EvtArea *items[1];
} EvtAreaList;

extern EvtAreaList *gEvtAreaNearList;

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
