/* The renderer: polygons in 3D. */
#include "th_render.h"

#define MAX_STRIP 70
#define RED(c) ((s32)(((c) & 0xFF0000) >> 16) * 0.0039215697f)
#define GREEN(c) ((s32)(((c) & 0xFF00) >> 8) * 0.0039215697f)
#define BLUE(c) ((s32)((c) & 0xFF) * 0.0039215697f)
#define ALPHA(c) ((s32)((c) >> 25) * (1.0f / 128.0f))

/* one vertex of the strips as the VU takes them, three quadwords */
typedef struct {
    NJS_VECTOR pos;
    f32 u;
    f32 pad[3];
    f32 v;
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} ThPoly3DVertex;

extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern u8 njTexClamp;
extern u8 njTexFlip;
extern u32 njControl3DFlags;
extern s32 njCnkBlendMode;
extern s32 njConstantMaterialPacked;
extern s32 njCurrentTextureNum;
extern s32 njDrawFlags;
extern s32 thCurrentScreenPacket;
extern NJS_VECTOR *thPolygon3DSortPos;
extern ThModelCache thModelCache[500];
extern s32 thModelCacheCount;
extern ThStripNode *entry_strip_header(ThStripNode *);
extern ThQword *__th_get_poly3dpool_buffer(s32);
extern ThDrawEntry *__th_drawentry_trans(void);
extern ThDrawEntry *__th_drawentry_opaque(void);
extern void njCalcPoint(f32 *, NJS_VECTOR *, NJS_VECTOR *);
extern void scePrintf(const char *, ...);
extern s32 thTexListGetNum(s32);
extern void thMtxCopy(f32 *, f32 *);
extern void thCalcPoint(f32 *, NJS_VECTOR *, NJS_VECTOR *);

/* one vertex from a point list, for thPolygon3DAdd's type 3 */
void thPolygon3DSetVertex(ThPoly3DVertex *vertex, NJS_POINT3COL *points, s32 i) {
    f32 alpha;

    vertex->pos.x = points->p[i].x;
    vertex->pos.y = points->p[i].y;
    vertex->pos.z = points->p[i].z;
    vertex->u = ((s16 *)points->tex)[i * 2] * 0.0039215697f;
    vertex->v = ((s16 *)points->tex)[i * 2 + 1] * 0.0039215697f;
    vertex->r = points->col[i].argb.r * 0.0039215697f;
    alpha = 1.0f / 128.0f;
    vertex->g = points->col[i].argb.g * 0.0039215697f;
    vertex->b = points->col[i].argb.b * 0.0039215697f;
    do {
    } while (0); /* needed to match: it keeps the two sides apart */
    vertex->a = (s32)(points->col[i].color >> 25) * alpha;
}

/* Queue a triangle strip, cut into strips of at most 70 vertices. `type` is
 * the vertex format: 0 textured, 1 textured with offset colour, 2 plain, 3 a
 * point list (`prim` 1: as separate quads fanned about the first point). */
void thPolygon3DAdd(s32 texture, void *vertices, s32 count, s32 trans, s32 prim, s32 type) {
    ThDrawEntry *entry;
    ThQword *p;
    ThPoly3DVertex *d;
    s32 gsPrim;
    s32 i;
    s32 num = count;
    ThStripNode *node;
    s32 strips = 0;
    NJS_POINT3COL *points;
    NJS_POLYGON_VTX *vc;
    NJS_TEXTURE_VTX *vt;
    NJS_TEXTUREH_VTX *vo;
    s32 total;
    s32 left;
    s32 index;
    s32 end;
    s32 n;
    s32 j;
    u64 tag;
    u64 primTag;

    node = entry_strip_header(0);
    gsPrim = (prim & 7) | 8;
    node->texture = texture;
    node->blend = (njBlendSrcMode << 4) | njBlendDstMode;
    node->clamp = njTexClamp;
    node->flip = njTexFlip;
    node->flags |= 0x80;
    if (texture) {
        node->flags |= 2;
        gsPrim |= 0x10;
    }
    if (trans) {
        node->flags |= 4;
        gsPrim |= 0x40;
    }
    if (type == 3 && prim == 1) {
        num = num * 4 + 2;
    }
    node->heapBlock = -1;
    vo = vertices;
    vc = vertices;
    vt = vertices;
    points = vertices;
    total = 0;
    index = 0;
    left = num;
    while (left > MAX_STRIP) {
        left -= MAX_STRIP;
        total += MAX_STRIP;
        strips++;
    }
    if (left >= 3) {
        total += strips * 3;
        total += left;
        strips++;
    }
    /* the size of the packet in quadwords, not a number of strips */
    node->strips = strips * 2 + total * 3;
    p = __th_get_poly3dpool_buffer(node->strips);
    node->data = p;
    for (i = 0; i < strips; i++) {
        n = total;
        if (total >= MAX_STRIP) {
            n = MAX_STRIP;
        }
        p->w[0] = 8;
        p->w[1] = 0x1A;
        p->f[2] = -1.0f;
        p->w[3] = 0;
        p++;
        tag = (n | 0x8000) | (3UL << 60);
        primTag = ((u64)gsPrim << 47) | (1UL << 46);
        p->d[1] = 0x412;
        p->d[0] = tag | primTag;
        p++;
        d = (ThPoly3DVertex *)p;
        switch (type) {
        case 2:
            for (j = 0; j < n; j++) {
                d->pos.x = vc->x;
                d->pos.y = vc->y;
                d->pos.z = vc->z;
                d->r = RED(vc->col);
                d->g = GREEN(vc->col);
                d->b = BLUE(vc->col);
                d->a = ALPHA(vc->col);
                vc++;
                d++;
            }
            break;
        case 1:
            for (j = 0; j < n; j++) {
                d->pos.x = vo->x;
                d->pos.y = vo->y;
                d->pos.z = vo->z;
                d->u = vo->u;
                d->v = vo->v;
                d->r = RED(vo->bcol) + RED(vo->ocol);
                d->g = GREEN(vo->bcol) + GREEN(vo->ocol);
                d->b = BLUE(vo->bcol) + BLUE(vo->ocol);
                d->a = ALPHA(vo->bcol) + ALPHA(vo->ocol);
                if (d->r > 1.0f) {
                    d->r = 1.0f;
                }
                if (d->g > 1.0f) {
                    d->g = 1.0f;
                }
                if (d->b > 1.0f) {
                    d->b = 1.0f;
                }
                if (d->a > 1.0f) {
                    d->a = 1.0f;
                }
                d++;
                vo++;
            }
            break;
        case 0:
            for (j = 0; j < n; j++) {
                d->pos.x = vt->x;
                d->pos.y = vt->y;
                d->pos.z = vt->z;
                d->u = vt->u;
                d->v = vt->v;
                d->r = RED(vt->col);
                d->g = GREEN(vt->col);
                d->b = BLUE(vt->col);
                d->a = ALPHA(vt->col);
                vt++;
                d++;
            }
            break;
        case 3:
            end = index + n;
            if (prim != 1) {
                for (; index < end; index++) {
                    d->pos.x = points->p[index].x;
                    d->pos.y = points->p[index].y;
                    d->pos.z = points->p[index].z;
                    d->u = ((s16 *)points->tex)[index * 2] * 0.0039215697f;
                    d->v = ((s16 *)points->tex)[index * 2 + 1] * 0.0039215697f;
                    d->r = points->col[index].argb.r * 0.0039215697f;
                    d->g = points->col[index].argb.g * 0.0039215697f;
                    d->b = points->col[index].argb.b * 0.0039215697f;
                    d->a = (points->col[index].argb.a >> 1) * (1.0f / 128.0f);
                    d++;
                }
            } else {
                if (index == 0) {
                    thPolygon3DSetVertex(d++, points, 0);
                    index = 2;
                    thPolygon3DSetVertex(d++, points, 1);
                    thPolygon3DSetVertex(d++, points, 1);
                    thPolygon3DSetVertex(d++, points, 2);
                }
                while (index < end) {
                    thPolygon3DSetVertex(d++, points, 0);
                    thPolygon3DSetVertex(d++, points, index);
                    thPolygon3DSetVertex(d++, points, index);
                    index++;
                    thPolygon3DSetVertex(d++, points, index);
                }
                if (index == total - 1) {
                    thPolygon3DSetVertex(d++, points, 0);
                    thPolygon3DSetVertex(d++, points, index);
                }
            }
            break;
        }
        total -= n;
        p = (ThQword *)d;
        if (total < 4) {
            break;
        }
        switch (type) {
        case 2:
            vc -= 3;
            break;
        case 1:
            vo -= 3;
            break;
        case 0:
            vt -= 3;
            break;
        case 3:
            index -= 3;
            break;
        }
    }
    if ((ThQword *)node->data + node->strips != p) {
        scePrintf(STR_003FDB30, (ThQword *)node->data + node->strips, p, node->strips, ((u32)node->data - (u32)p) >> 4, strips, num, type);
    }
    if (trans) {
        entry = __th_drawentry_trans();
    } else {
        entry = __th_drawentry_opaque();
    }
    entry->flags |= 8;
    if (njControl3DFlags & 0x10) {
        entry->flags |= 0x10;
    }
    if (njControl3DFlags & 0x20) {
        entry->flags |= 0x20;
    }
    if (njControl3DFlags & 0x8000) {
        entry->flags |= 0x40;
        entry->blendMode = njCnkBlendMode;
    }
    entry->count = strips;
    entry->node = node;
    memcpy(entry->matrix, njCurrentMatrix, sizeof(entry->matrix));
    entry->screenPacket = thCurrentScreenPacket;
    entry->drawType = 0x1A;
    entry->constantMaterial = njConstantMaterialPacked;
    if (trans) {
        entry->pos.x = thPolygon3DSortPos->x;
        entry->pos.y = thPolygon3DSortPos->y;
        entry->pos.z = thPolygon3DSortPos->z;
        njCalcPoint(0, &entry->pos, &entry->pos);
    }
}

/* Queue a list of coloured points. */
void thPolygon3DPoint3ColEntry(NJS_POINT3COL *points, s32 count, s32 attr) {
    s32 texture;
    s32 trans = 0;

    if (attr & 0x40) {
        trans = 1;
    }
    if (attr < 0) {
        texture = thTexListGetNum(njCurrentTextureNum);
    } else {
        texture = 0;
    }
    {
        s32 prim = (attr & 0x20) ? 4 : 2;

        thPolygon3DSortPos = points->p;
        thPolygon3DAdd(texture, points, count, trans, prim, 3);
    }
}

void thPolygon3DEntry(s32 count, NJS_POLYGON_VTX *vertices) {
    NJS_VECTOR first;

    first.x = vertices->x;
    first.y = vertices->y;
    first.z = vertices->z;
    thPolygon3DSortPos = &first;
    thPolygon3DAdd(0, vertices, count, (njDrawFlags >> 5) & 1, 4, 2);
}

void thPolygon3DTextureHEntry(s32 texture, s32 count, NJS_TEXTUREH_VTX *vertices, s32 trans) {
    NJS_VECTOR first;

    first.x = vertices->x;
    first.y = vertices->y;
    first.z = vertices->z;
    thPolygon3DSortPos = &first;
    thPolygon3DAdd(texture, vertices, count, trans, 4, 1);
}

void thPolygon3DTextureEntry(s32 texture, s32 count, NJS_TEXTURE_VTX *vertices, s32 trans) {
    NJS_VECTOR first;

    first.x = vertices->x;
    first.y = vertices->y;
    first.z = vertices->z;
    thPolygon3DSortPos = &first;
    thPolygon3DAdd(texture, vertices, count, trans, 4, 0);
}

/* Transform a position (vectors[0]) by the matrix and a normal (vectors[1]) by
 * its rotation; returns 1 if the position is outside the depth range. */
s32 thTransformVertexNormal(NJS_VECTOR *vectors, f32 *matrix) {
    s32 clipped = 0;
    NJS_MATRIX rotation;
    NJS_VECTOR work;

    if (matrix == 0) {
        matrix = njCurrentMatrix;
    }
    thMtxCopy(rotation, matrix);
    work.x = vectors->x;
    work.y = vectors->y;
    work.z = vectors->z;
    rotation[12] = 0;
    rotation[13] = 0;
    rotation[14] = 0;
    rotation[15] = 1.0f;
    thCalcPoint(matrix, &work, &work);
    vectors[0].x = work.x;
    vectors[0].y = work.y;
    vectors[0].z = work.z;
    if (work.z < 1.0f) {
        clipped = 1;
    }
    if (65535.0f < work.z) {
        clipped = 1;
    }
    work.x = vectors[1].x;
    work.y = vectors[1].y;
    work.z = vectors[1].z;
    thCalcPoint(rotation, &work, &work);
    vectors[1].x = work.x;
    vectors[1].y = work.y;
    vectors[1].z = work.z;
    return clipped;
}

/* Find the model's cache entry, or claim a free one; 0 if all 500 are used. */
ThModelCache *thModelCacheGet(NJS_CNK_MODEL *model) {
    ThModelCache *cache = thModelCache;
    ThModelCache *empty = 0;
    s32 used = 0;
    s32 i = 0;

    for (; i < 500; i++, cache++) {
        if (cache->flags & 1) {
            if (cache->model == model && !(cache->flags & 0x20)) {
                /* matching quirk: the disc masks with a sign-extended ~4, so
                 * flags is signed here */
                cache->flags = ((s32)cache->flags | 2) & ~4;
                cache->age = 0;
                return cache;
            }
            used++;
        } else if (empty == 0) {
            empty = cache;
        }
        if (used >= thModelCacheCount && empty != 0) {
            break;
        }
    }
    if (thModelCacheCount >= 500) {
        scePrintf(STR_003FDB70, thModelCacheCount);
        return 0;
    }
    if (empty != 0) {
        empty->flags = 7;
        empty->age = 0;
        empty->draws = 0;
        empty->nodeCount = 0;
        thModelCacheCount++;
        empty->model = model;
        empty->nodes = 0;
        return empty;
    }
    scePrintf(STR_003FDB90, thModelCacheCount);
    return 0;
}
