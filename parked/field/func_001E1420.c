/* score 705. The face loop allocates its float registers differently. */
#include "common.h"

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

void FieldNodeTranslate(Vec4 *);
void FieldNodeRotate(s32 *);
void func_002148A8(Vec4 *, Vec4 *);

s32 func_001E1420(f32 *pos, f32 r, Area *a) {
    Vec4 n;
    Vec4 c;
    Vec4 at;
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 turned;
    s32 hit;
    s32 i;
    s8 flags;
    flags = a->flags;
    hit = 1;
    turned = 1;
    if (!(flags & 4)) {
        turned = 0;
    }
    (*((s32 (**)(void)) 0x10087C))();
    x = a->pos[0];
    y = a->pos[1];
    z = a->pos[2];
    if (a->link != 0) {
        x += a->link->pos[0];
        y += a->link->pos[1];
        z += a->link->pos[2];
    }
    sx = 1.0f;
    sy = 1.0f;
    sz = 1.0f;
    if (flags & 8) {
        sx = a->scale[0];
        sy = a->scale[1];
        sz = a->scale[2];
    }
    for (i = 0; i < 6; i++) {
        f32 *f = &D_00238F08[i].x;
        nx = *(f++);
        ny = *(f++);
        nz = *f;
        cx = ((a->half[0] * 0.5f) * sx) * nx;
        cy = ((a->half[1] * 0.5f) * sy) * ny;
        cz = ((a->half[2] * 0.5f) * sz) * nz;
        if (turned) {
            cx += a->ofs[0];
            cy += a->ofs[1];
            cz += a->ofs[2];
            n.x = nx;
            n.y = ny;
            n.z = nz;
            n.w = 0.0f;
            c.x = cx;
            c.y = cy;
            c.z = cz;
            c.w = 1.0f;
            at.x = x;
            at.y = y;
            at.z = z;
            at.w = 1.0f;
            (*((void (**)(s32)) 0x100A98))(0);
            FieldNodeTranslate(&at);
            FieldNodeRotate(a->rot);
            func_002148A8(&n, &n);
            func_002148A8(&c, &c);
            cx = c.x;
            do {
                cy = c.y;
            }
            while (0);
            cz = c.z;
            nx = n.x;
            ny = n.y;
            nz = n.z;
        } else {
            cx = cx + x;
            cy = cy + y;
            cz = cz + z;
        }
        dx = pos[0] - cx;
        dy = pos[1] - cy;
        dz = pos[2] - cz;
        if (r < (((dy * ny) + (dx * nx)) + (dz * nz))) {
            hit = 0;
            break;
        }
    }
    (*((void (**)(void)) 0x10080C))();
    return hit;
}
