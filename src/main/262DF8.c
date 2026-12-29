#include "common.h"

s32 thCnkVlistHasVertexNF(s16 *p) {
    s32 type = *p++;
    u16 size;

    if (type != 0xFF) {
        do {
            size = *(u16 *)p;
            p += 3;
            if ((type & 0xFF) == 0x2C) {
                return 1;
            }
            p = (s16 *)((u8 *)p + (size * 4 - 4));
            type = *p++;
        } while (type != 0xFF);
    }
    return 0;
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    Vec pos;
    Vec normal;
} VecNormal;
typedef struct {
    Vec pos;
    Vec normal;
    u8 pad18[8];
    f32 a;
    f32 r;
    f32 g;
    f32 b;
    u8 pad30[8];
    s32 state;
    s32 flags;
} Vertex;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
} ModelCache;
extern Vertex *njVertexBuffer;
extern s32 thVertexCount;
extern s32 thVlistVertexCount;
extern s32 D_002E7070;
extern u32 cnkMorphVertices;
extern s32 njCnkMotion;
extern s32 thCnkDrawType;
extern ModelCache *thCurrentModelCache;
extern s32 cnkMorphParts;
extern char D_003FD778[];
extern s32 thCnkVlistHasVertexNF(s16 *);
extern s32 njCnkShapeGetVertex(Vec *, Vec *, s32);
extern s32 thTransformVertexNormal(Vertex *, s32);
extern void scePrintf(const char *, ...);

/* Read a model's vertex list into the vertex buffer; true when vertices were transformed. */
s32 thCnkVlistDraw(s16 *list, s32 shape, s32 transform) {
    Vec pos;
    Vec normal;
    Vertex t;
    s32 transformed;
    Vertex *buffer = njVertexBuffer;
    s16 *start = list;
    s32 type;
    s32 head;
    s32 size;
    s32 offset;
    s32 count;
    s32 clipped;
    s32 i;
    f32 *data;
    Vertex *v;

    if (transform == 0) {
        transformed = thCnkVlistHasVertexNF(list);
    } else {
        transformed = 1;
    }
    clipped = 0;
    while ((head = *list++) != 0xFF) {
        size = *(u16 *)list++;
        offset = *list++;
        count = *list++;
        data = (f32 *)list;
        if (!(head & 0x8000)) {
            D_002E7070 = 0;
            thVlistVertexCount = 0;
        }
        head &= ~0x8000;
        thVertexCount += count;
        v = buffer + offset;
        type = head & 0xFF;
        switch (type) {
        case 0x22:
            for (i = 0; i < count; i++) {
                v->pos.x = *data++;
                v->pos.y = *data++;
                v->pos.z = *data++;
                v->state = 0;
                v->flags = 0xA;
                v++;
            }
            break;
        case 0x29:
            if (thCnkDrawType != 0x12) {
                if (transform == 0) {
                    thCurrentModelCache->flags |= 0x400;
                }
                if (shape != 0 && cnkMorphVertices != 0) {
                    for (i = 0; i < count; i++) {
                        s32 index;
                        s32 kind;

                        v->pos.x = *data++;
                        v->pos.y = *data++;
                        v->pos.z = *data++;
                        v->normal.x = *data++;
                        v->normal.y = *data++;
                        v->normal.z = *data++;
                        v->state = 2;
                        v->flags = 0x26;
                        index = offset + i;
                        kind = njCnkShapeGetVertex(&pos, &normal, index);
                        if (kind == 3) {
                            VecNormal *d = (VecNormal *)(index * sizeof(VecNormal) + cnkMorphVertices);

                            cnkMorphParts = 2;
                            d->pos.x = pos.x;
                            d->pos.y = pos.y;
                            d->pos.z = pos.z;
                            d->normal.x = normal.x;
                            d->normal.y = normal.y;
                            d->normal.z = normal.z;
                        } else if (kind == 1) {
                            Vec *d = (Vec *)(index * sizeof(Vec) + cnkMorphVertices);

                            cnkMorphParts = 0;
                            d->x = pos.x;
                            d->y = pos.y;
                            d->z = pos.z;
                        } else if (kind == 2) {
                            Vec *d = (Vec *)(index * sizeof(Vec) + cnkMorphVertices);

                            cnkMorphParts = 1;
                            d->x = normal.x;
                            d->y = normal.y;
                            d->z = normal.z;
                        }
                        v++;
                    }
                } else if (transformed == 0) {
                    for (i = 0; i < count; i++) {
                        v->pos.x = *data++;
                        v->pos.y = *data++;
                        v->pos.z = *data++;
                        v->normal.x = *data++;
                        v->normal.y = *data++;
                        v->normal.z = *data++;
                        v->state = 0;
                        v->flags = 0x26;
                        v++;
                    }
                } else {
                    for (i = 0; i < count; i++) {
                        v->pos.x = *data++;
                        v->pos.y = *data++;
                        v->pos.z = *data++;
                        v->normal.x = *data++;
                        v->normal.y = *data++;
                        v->normal.z = *data++;
                        v->state = 1;
                        v->flags = 6;
                        transformed = 1;
                        clipped += thTransformVertexNormal(v, 0);
                        v++;
                    }
                }
            } else {
                for (i = 0; i < count; i++) {
                    v->pos.x = *data++;
                    v->pos.y = *data++;
                    v->pos.z = *data++;
                    v->normal.x = *data++;
                    v->normal.y = *data++;
                    v->normal.z = *data++;
                    v->state = 0;
                    v->flags = 0x26;
                    v++;
                }
            }
            break;
        case 0x2C:
            for (i = 0; i < count; i++) {
                u32 word = ((u32 *)data)[6];
                f32 weight = ((word >> 16) & 0xFF) * 0.0039215697f;

                v = buffer + offset + (word & 0xFFFF);
                v->state = 1;
                v->flags = 6;
                if (((head >> 8) & 3) == 0) {
                    v->pos.x = *data++;
                    v->pos.y = *data++;
                    v->pos.z = *data++;
                    v->normal.x = *data++;
                    v->normal.y = *data++;
                    v->normal.z = *data++;
                    transformed = 1;
                    clipped += thTransformVertexNormal(v, 0);
                    v->pos.x *= weight;
                    v->pos.y *= weight;
                    v->pos.z *= weight;
                } else {
                    t.pos.x = *data++;
                    t.pos.y = *data++;
                    t.pos.z = *data++;
                    t.normal.x = *data++;
                    t.normal.y = *data++;
                    t.normal.z = *data++;
                    transformed = 1;
                    clipped += thTransformVertexNormal(&t, 0);
                    v->pos.x += t.pos.x * weight;
                    v->pos.y += t.pos.y * weight;
                    v->pos.z += t.pos.z * weight;
                }
                data++;
            }
            break;
        case 0x2A:
            for (i = 0; i < count; i++) {
                u32 color;

                v->pos.x = *data++;
                v->pos.y = *data++;
                v->pos.z = *data++;
                v->normal.x = *data++;
                v->normal.y = *data++;
                v->normal.z = *data++;
                color = *(u32 *)data++;
                v->a = (s32)(color >> 25) * (1.0f / 128.0f);
                v->r = (s32)((color >> 16) & 0xFF) * 0.0039215697f;
                v->g = (s32)((color & 0xFF00) >> 8) * 0.0039215697f;
                v->b = (s32)(color & 0xFF) * 0.0039215697f;
                v->state = 0;
                v->flags = 0xC;
                v++;
            }
            break;
        default:
            scePrintf(D_003FD778, list - 4, start, type, njCnkMotion, shape, thCnkDrawType);
            break;
        }
        D_002E7070 += clipped;
        if ((head & 0xFF00) == 0x200 || type != 0x2C) {
            thVlistVertexCount += count;
        }
        list += size * 2 - 2;
    }
    return transformed;
}
