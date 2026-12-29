/* Loading the map's event areas. */
#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

typedef struct {
    u8 unk0[0x8];
    f32 pos[3];
} AreaModel;

typedef struct {
    u8 unk0[0xC];
    AreaModel *model;
} AreaChr;

typedef struct {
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
    u8 unk20[0xC];
    f32 ofs[3];
    s32 rot[3];
    f32 scale[3];
    f32 radius;
    union {
        f32 v[9];
        f32 corner[2][3];
    } box;
} Area;

typedef struct {
    s8 type;
    u8 target;
    s8 mode;
    s8 chk;
    u16 start;
    u16 count;
    u8 flags;
    u8 unk9[0x3];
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

extern s32 gEvtAreaShapeCodes[];
extern s32 gEvtAreaChkCodes[];
extern s32 gEvtAreaAttrCodes[];
extern s32 gEvtAreaModeCodes[];
AreaChr *ChrTenantGet(s32);
Area *EvtAreaGet(s32);
void EvtAreaSetCount(s32);
AreaModel *FldObjGet(s32);

/* Sets the areas up from the map's list of them. */
void EvtAreaLoad(AreaSrc *src, s32 n) {
    f32 cx, cy, cz;
    f32 h, r;
    f32 x, y, z;
    s32 i;

    EvtAreaSetCount(n);
    for (i = 0; i < n; i++) {
        AreaSrc *s = &src[i];
        f32 (**root)(f32) = (f32 (**)(f32))sqrtfSlot; /* matching quirk */
        Area *o = EvtAreaGet(i);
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
                o->link = FldObjGet(s->linkId);
                break;
            case 2:
                o->link = ChrTenantGet(s->linkId)->model;
                break;
            }
        }
        o->shape = gEvtAreaShapeCodes[s->type];
        if (o->shape != 0) {
            o->flags &= ~4;
        }
        o->chk = gEvtAreaChkCodes[s->chk];
        o->attr = gEvtAreaAttrCodes[s->attr];
        o->mode = gEvtAreaModeCodes[s->mode];
        o->scale[0] = 1.0f;
        o->scale[1] = 1.0f;
        o->scale[2] = 1.0f;
        o->ofs[0] = 0.0f;
        o->ofs[1] = 0.0f;
        o->ofs[2] = 0.0f;
        o->result = 0;
        switch (s->type) {
        case 0: {
            f32 *b = o->box.v;
            cx = (s->p1.x + s->p0.x) * 0.5f;
            cy = (s->p1.y + s->p0.y) * 0.5f;
            cz = (s->p1.z + s->p0.z) * 0.5f;
            x = s->p0.x - cx;
            y = s->p0.y - cy;
            z = s->p0.z - cz;
            o->radius = (*root)(x * x + y * y + z * z);
            o->pos[0] = cx;
            o->pos[1] = cy;
            o->pos[2] = cz;
            o->box.v[0] = __builtin_fabsf(s->p0.x - s->p1.x);
            b[1] = __builtin_fabsf(s->p0.y - s->p1.y);
            b[2] = __builtin_fabsf(s->p0.z - s->p1.z);
            break;
        }
        case 1: {
            f32 *b;
            h = s->h;
            cx = (s->p0.x + s->p1.x) * 0.5f;
            cy = (s->p0.y + s->p1.y) * 0.5f + h * 0.5f;
            cz = (s->p0.z + s->p1.z) * 0.5f;
            o->pos[0] = cx;
            o->pos[1] = cy;
            o->pos[2] = cz;
            b = o->box.v;
            b[0] = s->p0.x - cx;
            b[1] = s->p0.y - cy;
            b[2] = s->p0.z - cz;
            b[3] = s->p1.x - cx;
            b[4] = s->p1.y - cy;
            b[5] = s->p1.z - cz;
            b[6] = s->h;
            x = o->box.v[0];
            y = o->box.v[1];
            z = o->box.v[2];
            o->radius = (*root)(x * x + y * y + z * z);
            break;
        }
        case 2: {
            f32 *b = o->box.v;
            r = s->r;
            h = s->h;
            cx = s->p0.x;
            cy = s->p0.y + h * 0.5f;
            cz = s->p0.z;
            o->pos[0] = cx;
            o->pos[2] = cz;
            o->pos[1] = cy;
            o->radius = (*root)(r * r + h * 0.25f * h);
            o->box.v[0] = 0.0f;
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
