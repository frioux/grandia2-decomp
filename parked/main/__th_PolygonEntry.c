/* score 220: at the end the disc has the address of the entry before the load of the front and opaque counts; the registers of the count follow. */
#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    f32 x, y;
} Point;
typedef struct {
    s16 u, v;
} Uv;
typedef union {
    u32 rgba;
    f32 f;
} Color;
typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
} TexVertex;
typedef struct {
    f32 x, y, z;
    u32 color;
} Vertex;
/* A corner whose two colours are to be mixed. */
typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
    u32 color2;
} LitVertex;
typedef struct {
    u32 id;
    u32 clut;
} Tex;
typedef struct {
    Point *pos;
    Color *color;
    Uv *uv;
    s32 count;
} Points2D;
typedef struct {
    Points2D *points;
    f32 depth;
    s32 flags;
} Draw2D;
typedef struct {
    Vec *pos;
    Color *color;
    Uv *uv;
} Points3D;
typedef struct {
    Points3D *points;
    f32 depth;
    s32 flags;
} Draw3D;
typedef struct {
    Tex *tex;
    void *vertices;
    s32 count;
    s32 list;
    u32 flags;
    u32 clut;
    s32 seq;
    f32 z;
} Entry;

extern Entry thPolygonEntries[];
extern u32 thPolygonEntryCount;
extern s32 thPolygonEntrySeq;
extern s32 thPolygonSortEnabled;
extern s32 njTexClamp;
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern u32 thOpaquePolygonCount;
extern u32 thTransPolygonCount;
extern u32 thFrontPolygonCount;
extern Entry *thOpaquePolygonList[];
extern Entry *thTransPolygonList[];
extern Entry *thFrontPolygonList[];
extern void scePrintf(const char *, ...);
extern void *__th_get_polyvtx_buff_pt(u32);
extern f32 thDepthBias(f32);
extern void thCalcPoint(void *, Vec *, Vec *);
extern void thConstantMaterialColor(u8 *, u8 *, u8 *, u8 *);
extern void thSpriteCalcCorners(void *, Vec *, s32, void *, u32);
extern void thPolygonInsetUV(Tex *, void *, s32);
extern void thPointsInvDepth6(f32 *, void *, s32);
extern void thPointsInvDepth4(void *, s32);
extern void thPolygonEntryCopyVertices(Entry *, Tex *, s32, void *);
extern void thPolygonEntryLineStrip(void *, Tex *, s32, s32);
extern void thPolygonEntryQuad(Entry *, Tex *, s32, void *);
extern void thScrollMapVertices(Entry *, s32 *, void *);

#define ENTRY thPolygonEntries[thPolygonEntryCount]
#define R(c) ((s32)(((c) & 0xFF0000) >> 16) * 0.00392157f)
#define G(c) ((s32)(((c) & 0xFF00) >> 8) * 0.00392157f)
#define B(c) ((s32)((c) & 0xFF) * 0.00392157f)

#define COL (a << 24) | (r << 16) | (g << 8) | b
#define COPY out->x = points->pos[i].x; out->y = points->pos[i].y; out->z = z;
/* Queue a polygon of one of the kinds the library draws in 2D. */
void __th_PolygonEntry(Tex *tex, s32 type, void *data, s32 count, s32 flags) {
    if (thPolygonEntryCount >= 600) {
        scePrintf(STR_003FDEB8, thPolygonEntryCount);
    }
    ENTRY.tex = tex;
    if (tex != 0) {
        ENTRY.clut = tex->clut;
    }
    ENTRY.flags = flags | 0x400;
    if (njTexClamp == 2) {
        ENTRY.flags = flags | 0xC00;
    } else if (njTexClamp == 1) {
        ENTRY.flags = flags | 0x1400;
    } else if (njTexClamp == 3) {
        ENTRY.flags = flags | 0x1C00;
    }
    if (thPolygonSortEnabled == 0) {
        ENTRY.seq = thPolygonEntrySeq++;
    } else {
        ENTRY.seq = 0xFFFFFFF;
    }
    switch (type) {
    case 2: {
        TexVertex *v;
        s32 i;

        thPolygonEntryCopyVertices(&ENTRY, tex, count, data);
        thPolygonInsetUV(tex, ENTRY.vertices, count);
        thPointsInvDepth6(&ENTRY.z, ENTRY.vertices, count);
        v = ENTRY.vertices;
        for (i = 0; i < count; i++) {
            u32 color = v->color;

            v->color = ((color >> 1) & 0xFF000000) | (color & 0xFFFFFF);
            v++;
        }
        break;
    }
    case 4:
        thPolygonEntryCopyVertices(&ENTRY, tex, count, data);
        ENTRY.flags |= 4;
        ENTRY.z = ((Vertex *)ENTRY.vertices)->z;
        if (tex->id == 0x92 || tex->id == 0x89000002 || tex->id == 0x91 || tex->id == 0x92 || tex->id == 0x93
            || tex->id == 0x94 || tex->id == 0x95 || tex->id == 0x96 || tex->id == 0x97 || tex->id == 0x98
            || tex->id == 0x99 || tex->id == 0x9A) {
            ENTRY.flags &= ~0x400;
        }
        break;
    case 10:
        thPolygonEntryCopyVertices(&ENTRY, tex, count, data);
        thPolygonInsetUV(tex, ENTRY.vertices, count);
        ENTRY.z = ((Vertex *)ENTRY.vertices)->z;
        break;
    case 11: {
        LitVertex *src = data;
        s32 i;
        TexVertex *out = __th_get_polyvtx_buff_pt(count * sizeof(TexVertex));

        ENTRY.vertices = out;
        for (i = 0; i < count; i++) {
            f32 r, g, b;

            out->x = src->x;
            out->y = src->y;
            out->z = src->z;
            out->u = src->u;
            out->v = src->v;
            r = R(src->color) * 0.5f + R(src->color2) * 0.5f;
            g = G(src->color) * 0.5f + G(src->color2) * 0.5f;
            b = B(src->color) * 0.5f + B(src->color2) * 0.5f;
            if (r > 1.0f) {
                r = 1.0f;
            }
            if (g > 1.0f) {
                g = 1.0f;
            }
            if (b > 1.0f) {
                b = 1.0f;
            }
            {
                u32 alpha = 0xFF000000;

                out->color = (alpha | (u32)(b * 255.0f)) | (((u32)(g * 255.0f) << 8) | ((u32)(r * 255.0f) << 16));
            }
            src++;
            out++;
        }
        thPolygonInsetUV(tex, ENTRY.vertices, count);
        thPointsInvDepth6(&ENTRY.z, ENTRY.vertices, count);
        break;
    }
    case 1:
        thPolygonEntryCopyVertices(&ENTRY, 0, count, data);
        thPointsInvDepth4(ENTRY.vertices, count);
        ENTRY.z = ((Vertex *)ENTRY.vertices)->z;
        break;
    case 3:
        thPolygonEntryQuad(&ENTRY, tex, count, data);
        ENTRY.flags |= 1;
        break;
    case 8: {
        Draw2D *draw = data;
        Points2D *points = draw->points;
        f32 z;
        s32 i;

        count = points->count;
        switch (draw->flags & 0xF) {
        default:
            ENTRY.flags |= 0x20;
            break;
        case 1:
            ENTRY.flags |= 1;
            break;
        case 2:
            if (!(draw->flags & 0x20)) {
                ENTRY.flags |= 0x10;
            }
            break;
        }
        if (tex != 0 && (draw->flags & 0x80000000)) {
            TexVertex *out = __th_get_polyvtx_buff_pt(count * sizeof(TexVertex));

            ENTRY.vertices = out;
            z = thDepthBias(draw->depth);
            ENTRY.z = z;
            for (i = 0; i < count; i++) {
                COPY
                out->u = points->uv[i].u;
                out->v = points->uv[i].v;
                out->color = points->color[i].rgba;
                out++;
            }
            thPolygonInsetUV(tex, ENTRY.vertices, count);
        } else {
            Vertex *out = __th_get_polyvtx_buff_pt(count * sizeof(Vertex));

            z = thDepthBias(draw->depth);
            ENTRY.vertices = out;
            ENTRY.z = z;
            for (i = 0; i < count; i++) {
                COPY
                out->color = points->color[i].rgba;
                out++;
            }
        }
        break;
    }
    case 12:
        thPolygonEntryLineStrip(data, tex, count, 1);
        count++;
        break;
    case 5:
        thPolygonEntryLineStrip(data, tex, count, 0);
        break;
    case 7: {
        Draw3D *draw = data;
        Points3D *points = draw->points;
        Vec p;

        if (draw->flags & 2) {
            ENTRY.flags |= 0x10;
        } else if (draw->flags & 1) {
            scePrintf(STR_003FDEE0);
            for (;;) {
            }
        } else {
            ENTRY.flags |= 8;
        }
        if (tex != 0) {
            TexVertex *out = __th_get_polyvtx_buff_pt(count * sizeof(TexVertex));
            s32 i;

            ENTRY.vertices = out;
            ENTRY.z = points->pos[0].z;
            for (i = 0; i < count; i++) {
                p.x = points->pos[i].x;
                p.y = points->pos[i].y;
                p.z = points->pos[i].z;
                thCalcPoint(0, &p, &p);
                out->x = p.x;
                out->y = p.y;
                out->z = p.z;
                out->u = points->uv[i].u;
                out->v = points->uv[i].v;
                out->color = points->color[i].rgba;
                out++;
            }
        } else {
            Vertex *out = __th_get_polyvtx_buff_pt(count * sizeof(Vertex));
            s32 i;

            ENTRY.vertices = out;
            ENTRY.z = points->pos[0].z;
            for (i = 0; i < count; i++) {
                p.x = points->pos[i].x;
                p.y = points->pos[i].y;
                p.z = points->pos[i].z;
                thCalcPoint(0, &p, &p);
                out->x = p.x;
                out->y = p.y;
                out->z = p.z;
                out->color = points->color[i].rgba;
                out++;
            }
        }
        break;
    }
    case 6: {
        Draw2D *draw = data;
        Point *pos;
        TexVertex *out = __th_get_polyvtx_buff_pt(4 * sizeof(TexVertex));
        s32 cell;
        Vec p;
        u8 r, g, b, a;

        pos = (Point *)draw->points;
        cell = count;
        if (tex->id == 0xFDE8 || tex->id == 0x88000000 || tex->id == 0x89000005
            || (tex->id & 0xFFFF0000) == 0x89100000 || (tex->id & 0xFFFF0000) == 0x88100000) {
            ENTRY.flags &= ~0x400;
        }
        ENTRY.vertices = out;
        p.x = pos->x;
        p.y = pos->y;
        p.z = thDepthBias(draw->depth);
        ENTRY.z = p.z;
        b = 0xFF;
        g = 0xFF;
        r = 0xFF;
        a = 0x80;
        if (draw->flags & 2) {
            thConstantMaterialColor(&r, &g, &b, &a);
        }
        thSpriteCalcCorners(draw, &p, cell, out, COL);
        count = 4;
        break;
    }
    case 9:
        thScrollMapVertices(&ENTRY, &count, data);
        ENTRY.flags |= 0x44;
        break;
    case 13: {
        Vertex *out = __th_get_polyvtx_buff_pt(sizeof(Vertex));
        f32 z;

        ENTRY.vertices = out;
        z = thDepthBias(-*(f32 *)data);
        out->z = z;
        ENTRY.z = z;
        ENTRY.flags |= 0x8000;
        break;
    }
    }
    ENTRY.count = count;
    if (type == 5 || type == 7) {
        ENTRY.list = 2;
        if (thFrontPolygonCount >= 50) {
            scePrintf(STR_003FDF18);
            thFrontPolygonCount--;
        }
        thFrontPolygonList[thFrontPolygonCount++] = &ENTRY;
    } else if (flags & 2) {
        ENTRY.list = 1;
        if (thTransPolygonCount >= 600) {
            scePrintf(STR_003FDF48, thTransPolygonCount);
            thTransPolygonCount++;
        } else {
            thTransPolygonList[thTransPolygonCount++] = &ENTRY;
        }
    } else {
        ENTRY.list = 0;
        if (thOpaquePolygonCount >= 50) {
            scePrintf(STR_003FDF78);
            thOpaquePolygonCount--;
        }
        thOpaquePolygonList[thOpaquePolygonCount++] = &ENTRY;
    }
    ENTRY.flags |= njBlendSrcMode << 28;
    ENTRY.flags |= (njBlendDstMode & 0xF) << 24;
    thPolygonEntryCount++;
}
