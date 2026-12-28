/* score 1420. Float register choice in the capsule case. */
#include "common.h"

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

typedef struct AreaModel {
    u8 pad0[8];
    f32 pos[3];
} AreaModel;

typedef struct AreaChr {
    u8 pad0[0xC];
    AreaModel *model;
} AreaChr;

typedef struct Area {
    s16 kind;
    s16 id;
    s8 state;
    s8 target;
    s8 shape;
    u8 flags;
    s8 mode;
    u8 chk;
    s8 attr;
    s8 result;
    AreaModel *link;
    u16 start;
    s16 count;
    f32 pos[3];
    u8 pad20[0xC];
    f32 ofs[3];
    s32 rot[3];
    f32 scale[3];
    f32 radius;
    f32 box[9];
} Area;

typedef struct AreaSrc {
    s8 type;
    u8 target;
    s8 mode;
    s8 chk;
    u16 start;
    u16 count;
    u8 flags;
    u8 pad9[3];
    s8 attr;
    s8 link;
    s16 linkId;
    VuVec3 p0;
    VuVec3 p1;
    VuVec3 base;
    VuVec3 rot;
    f32 r;
    f32 h;
} AreaSrc;

extern s32 D_002394B8[];
extern s32 D_002394C8[];
extern s32 D_002394D8[];
extern s32 D_002394E8[];

AreaChr *ChrTenantGet(s32);
Area *func_001E1B18(s32);
void EvtAreaSetCount(s32);
AreaModel *func_0020DD80(s32);

/* Sets the areas up from the map's list of them. */
void EvtAreaLoad(AreaSrc *src, s32 n) {
    f32 cx, cy, cz;
    s32 i;

    EvtAreaSetCount(n);
    for (i = 0; i < n; i++) {
        AreaSrc *s = &src[i];
        Area *o = func_001E1B18(i);
        o->id = i;
        o->kind = 0x10;
        o->state = 0;
        o->target = s->target;
        o->flags = s->flags;
        o->result = 0;
        o->link = 0;
        if (o->target != 3) {
            switch (s->link) {
            case 0:
                o->link = 0;
                break;
            case 1:
                o->link = func_0020DD80(s->linkId);
                break;
            case 2:
                o->link = ChrTenantGet(s->linkId)->model;
                break;
            }
        }
        o->shape = D_002394B8[s->type];
        if (o->shape != 0) {
            o->flags &= ~4;
        }
        o->chk = D_002394C8[s->chk];
        o->attr = D_002394D8[s->attr];
        o->mode = D_002394E8[s->mode];
        o->scale[0] = 1.0f;
        o->scale[1] = 1.0f;
        o->scale[2] = 1.0f;
        o->ofs[0] = 0.0f;
        o->ofs[1] = 0.0f;
        o->ofs[2] = 0.0f;
        o->result = 0;
        switch (s->type) {
        case 0: {
            f32 dx, dy, dz;
            f32 *b = o->box;
            cx = (s->p1.x + s->p0.x) * 0.5f;
            cy = (s->p1.y + s->p0.y) * 0.5f;
            cz = (s->p1.z + s->p0.z) * 0.5f;
            dx = s->p0.x - cx;
            dy = s->p0.y - cy;
            dz = s->p0.z - cz;
            o->radius = (*(f32 (**)(f32))0x101994)(dx * dx + dy * dy + dz * dz);
            o->pos[0] = cx;
            o->pos[1] = cy;
            o->pos[2] = cz;
            o->box[0] = __builtin_fabsf(s->p0.x - s->p1.x);
            b[1] = __builtin_fabsf(s->p0.y - s->p1.y);
            b[2] = __builtin_fabsf(s->p0.z - s->p1.z);
            break;
        }
        case 1: {
            f32 h = s->h;
            f32 *b;
            cx = (s->p0.x + s->p1.x) * 0.5f;
            cy = (s->p0.y + s->p1.y) * 0.5f + h * 0.5f;
            cz = (s->p0.z + s->p1.z) * 0.5f;
            o->pos[0] = cx;
            o->pos[1] = cy;
            o->pos[2] = cz;
            b = o->box;
            o->box[0] = s->p0.x - cx;
            b[1] = s->p0.y - cy;
            b[2] = s->p0.z - cz;
            b[3] = s->p1.x - cx;
            b[4] = s->p1.y - cy;
            b[5] = s->p1.z - cz;
            b[6] = s->h;
            o->radius = (*(f32 (**)(f32))0x101994)(o->box[0] * o->box[0] + b[1] * b[1] + b[2] * b[2]);
            break;
        }
        case 2: {
            f32 h = s->h;
            f32 r = s->r;
            f32 *b = o->box;
            cx = s->p0.x;
            cy = s->p0.y + h * 0.5f;
            cz = s->p0.z;
            o->pos[0] = cx;
            o->pos[2] = cz;
            o->pos[1] = cy;
            o->radius = (*(f32 (**)(f32))0x101994)(r * r + h * 0.25f * h);
            o->box[0] = 0.0f;
            b[3] = r;
            b[4] = h;
            b[2] = 0.0f;
            b[1] = -h * 0.5f;
            break;
        }
        case 3:
            cx = s->p0.x;
            cy = s->p0.y;
            cz = s->p0.z;
            o->pos[0] = cx;
            o->pos[1] = cy;
            o->pos[2] = cz;
            o->radius = s->r;
            break;
        }
        if (o->flags & 4) {
            o->pos[0] = s->base.x;
            o->pos[1] = s->base.y;
            o->pos[2] = s->base.z;
            o->ofs[0] = cx - o->pos[0];
            o->ofs[1] = cy - o->pos[1];
            o->ofs[2] = cz - o->pos[2];
        }
        o->rot[0] = (s32)((double)s->rot.x * 65536.0 / 360.0);
        o->rot[1] = (s32)((double)s->rot.y * 65536.0 / 360.0);
        o->rot[2] = (s32)((double)s->rot.z * 65536.0 / 360.0);
        if (o->link != 0) {
            o->pos[0] -= o->link->pos[0];
            o->pos[1] -= o->link->pos[1];
            o->pos[2] -= o->link->pos[2];
        }
        switch (o->target) {
        case 0:
            o->start = s->start;
            o->count = s->count;
            break;
        case 3:
            o->start = s->linkId;
            o->count = s->link;
            break;
        default:
            o->start = s->link;
            o->count = s->linkId;
            break;
        }
    }
    EvtAreaSetCount(n);
}
