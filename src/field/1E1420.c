#include "common.h"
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
typedef struct Area {
    u8 pad0[7];
    u8 flags;
    u8 pad8[4];
    Model *link;
    u8 pad10[4];
    f32 pos[3];
    u8 pad20[0xC];
    f32 ofs[3];
    s32 rot[3];
    f32 scale[3];
    u8 pad50[4];
    f32 half[3];
} Area;
extern Vec4 D_00238F08[];

void MtxTranslateVec(Vec4 *);
void MtxRotateVec(s32 *);
void MtxTransformFull(Vec4 *, Vec4 *);

/* Whether pos is within r of an area that is a box: inside all six of its sides. */
s32 EvtAreaHitBox(f32 *pos, f32 r, Area *a) {
    Vec4 n;
    Vec4 c;
    Vec4 at;
    f32 ax, ay, az;
    f32 sx, sy, sz;
    f32 cx, cy, cz;
    f32 nx, ny, nz;
    f32 x, y, z;
    f32 *p;
    s32 turned;
    s32 hit;
    s32 i;
    s8 flags;

    flags = a->flags;
    hit = 1;
    turned = 0;
    if (flags & 4) {
        turned = 1;
    }
    njPushMatrixEx();
    ax = a->pos[0];
    ay = a->pos[1];
    az = a->pos[2];
    if (a->link != 0) {
        ax += a->link->pos[0];
        ay += a->link->pos[1];
        az += a->link->pos[2];
    }
    sx = sy = sz = 1.0f;
    if (flags & 8) {
        sx = a->scale[0];
        sy = a->scale[1];
        sz = a->scale[2];
    }
    for (i = 0; i < 6; i++) {
        p = &D_00238F08[i].x;
        nx = *p++;
        ny = *p++;
        nz = *p;
        x = a->half[0];
        y = a->half[1];
        z = a->half[2];
        x *= 0.5f;
        y *= 0.5f;
        z *= 0.5f;
        x *= sx;
        y *= sy;
        z *= sz;
        x *= nx;
        y *= ny;
        z *= nz;
        if (turned) {
            cx = a->ofs[0];
            cy = a->ofs[1];
            cz = a->ofs[2];
            x += cx;
            y += cy;
            z += cz;
            c.x = x;
            c.y = y;
            c.z = z;
            c.w = 1.0f;
            at.x = ax;
            at.y = ay;
            at.z = az;
            at.w = 1.0f;
            n.x = nx;
            n.y = ny;
            n.z = nz;
            n.w = 0.0f;
            njUnitMatrix(0);
            MtxTranslateVec(&at);
            MtxRotateVec(a->rot);
            MtxTransformFull(&n, &n);
            MtxTransformFull(&c, &c);
            cx = c.x;
            cy = c.y;
            cz = c.z;
            nx = n.x;
            ny = n.y;
            nz = n.z;
        } else {
            cx = x + ax;
            cy = y + ay;
            cz = z + az;
        }
        p = pos;
        x = *p++;
        y = *p++;
        z = *p;
        x -= cx;
        y -= cy;
        z -= cz;
        if (r < x * nx + y * ny + z * nz) {
            if (a != 0 || turned) { /* matching quirk: both arms are the same */
                hit = 0;
                break;
            } else {
                hit = 0;
                break;
            }
        }
    }
    njPopMatrixEx();
    return hit;
}
