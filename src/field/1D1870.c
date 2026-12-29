#include "common.h"
#include "field_evtarea.h"
#include "slots.h"

extern f32 gEvtAreaBoxNormals[6][4];
extern void MtxTranslateVec(f32 *v);
extern void MtxRotateVec(s32 *rot);
extern void MtxTransformFull(f32 *v, f32 *out);
extern f32 gAreaBoxSideNormalX;
extern f32 gAreaBoxSideNormalY;
extern f32 gAreaBoxSideNormalZ;
extern f32 gAreaBoxSideExtent;

/* whether `at` is within `reach` of one side of the box at most; the normal and half extent of that side go to gAreaBoxSideNormalX on */
s32 AreaTriggerBoxFacing(f32 *at, EvtArea *area, f32 reach) {
    f32 v[4];
    f32 w[4];
    f32 c[4];
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 py;
    f32 px;
    f32 pz;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 d;
    f32 *p;
    f32 unused[4]; /* the frame has room for one more vector */
    f32 *size;
    s32 flags = (s8) area->flags;
    s32 i;
    s32 hits;
    s32 turned;
    s32 r = 1;

    if (flags & 4) {
        turned = 1;
    } else {
        turned = 0;
    }
    ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
    x = area->pos[0];
    y = area->pos[1];
    z = area->pos[2];
    if (area->link != 0) {
        x += area->link->pos[0];
        y += area->link->pos[1];
        z += area->link->pos[2];
    }
    sx = sy = sz = 1.0f;
    if (flags & 8) {
        sx = area->scale[0];
        sy = area->scale[1];
        sz = area->scale[2];
    }
    hits = 0;
    for (i = 0; i < 6; i++) {
        f32 *edge;

        size = area->shapeData.box;
        ex = *size++;
        ey = *size++;
        ez = *size++;
        size = area->shapeData.box;
        ex *= 0.5f;
        ey *= 0.5f;
        ez *= 0.5f;
        ex *= sx;
        ey *= sy;
        ez *= sz;
        p = gEvtAreaBoxNormals[i];
        nx = *p++;
        ny = *p++;
        nz = *p++;
        ex *= nx;
        ey *= ny;
        ez *= nz;
        if (turned) {
            px = area->ofs[0];
            py = area->ofs[1];
            pz = area->ofs[2];
            ex += px;
            ey += py;
            ez += pz;
            v[0] = nx;
            v[1] = ny;
            v[2] = nz;
            p = w;
            *p++ = ex;
            *p++ = ey;
            *p++ = ez;
            *p = 1.0f;
            p = c;
            *p++ = x;
            *p++ = y;
            *p++ = z;
            *p = 1.0f;
            v[3] = 0;
            njUnitMatrix(0);
            MtxTranslateVec(c);
            MtxRotateVec(area->rot);
            MtxTransformFull(v, v);
            MtxTransformFull(w, w);
            px = w[0];
            py = w[1];
            pz = w[2];
            nx = v[0];
            ny = v[1];
            nz = v[2];
        } else {
            px = ex + x;
            py = ey + y;
            pz = ez + z;
        }
        p = at;
        ex = *p++;
        ey = *p++;
        ez = *p++;
        ex -= px;
        ey -= py;
        ez -= pz;
        d = ex * nx + ey * ny + ez * nz;
        if (d < 0.0f) {
            continue;
        }
        if (reach < d) {
            r = 0;
            break;
        }
        hits++;
        if (hits >= 2) {
            r = 0;
            break;
        }
        edge = size + (i >> 1);
        gAreaBoxSideExtent = *edge;
        gAreaBoxSideNormalX = -nx;
        gAreaBoxSideNormalY = ny;
        gAreaBoxSideNormalZ = -nz;
    }
    njPopMatrixEx();
    return r;
}
