/* The renderer: filling a polygon entry's vertices. */
#include "common.h"

typedef struct {
    s32 unk0;
    void *vertices;
    u8 unk8[0x8];
    u32 flags;
    u8 unk14[0x8];
    f32 z;
} Entry;

typedef struct {
    f32 x;
    f32 y;
} Point;

typedef union {
    u32 packed;
    u8 part[4];
} Color;

typedef struct {
    s16 u;
    s16 v;
} Coord;

typedef struct {
    Point *points;
    Color *colors;
    Coord *coords;
} Lines;

typedef struct {
    Lines *lines;
    f32 depth;
    u32 flags;
} Draw;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Textured;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Plain;

typedef struct {
    f32 x;
    f32 y;
} Pos;

typedef struct {
    s16 u;
    s16 v;
} Uv;

typedef struct {
    Pos *pos;
    Color *color;
    Uv *uv;
} Source;

typedef struct {
    Source *source;
    f32 depth;
} Args;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} TexVertex;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Vertex;

typedef struct {
    s32 unk0;
    void *vertices;
    u8 unk8[0x14];
    f32 z;
} Prim;

extern void *__th_get_polyvtx_buff_pt(s32);
extern void memcpy(s32, s32, s32);
extern s32 thPolygonEntryCount;
extern Entry thPolygonEntries[];
extern char D_003FDE80[];
extern f32 thInvDepth(f32);
extern void scePrintf(char *, ...);
extern f32 thDepthBias(f32);
extern void thPolygonInsetUV(s32, void *, s32);

void thPolygonEntryCopyVertices(Entry *o, s32 arg1, s32 count, s32 data) {
    s32 size;
    s32 buffer;

    if (arg1 != 0) {
        s32 size24 = count * 0x18;
        s32 buffer24 = __th_get_polyvtx_buff_pt(size24);

        o->vertices = (void *)buffer24;
        memcpy(buffer24, data, size24);
    } else {
        s32 size16 = count * 0x10;
        s32 buffer16 = __th_get_polyvtx_buff_pt(size16);

        thPolygonEntries[thPolygonEntryCount].vertices = (void *)buffer16;
        memcpy(buffer16, data, size16);
    }
}

/* Queue a strip of lines through a run of points, closing it if asked. */
void thPolygonEntryLineStrip(Draw *draw, s32 textured, s32 count, s32 closed) {
    Lines *lines = draw->lines;
    s32 total = count + (closed != 0);
    f32 z = thInvDepth(draw->depth);
    u32 flags = draw->flags;
    s32 i;

    thPolygonEntries[thPolygonEntryCount].z = z;
    if (flags & 2) {
        thPolygonEntries[thPolygonEntryCount].flags |= 0x10;
    } else if (flags & 1) {
        scePrintf(D_003FDE80);
        for (;;) {
        }
    } else {
        thPolygonEntries[thPolygonEntryCount].flags |= 8;
    }
    if (textured) {
        Textured *v = (Textured *)__th_get_polyvtx_buff_pt(total * sizeof(Textured));

        thPolygonEntries[thPolygonEntryCount].vertices = v;
        for (i = 0; i < count; i++) {
            v->x = lines->points[i].x;
            v->y = lines->points[i].y;
            v->z = z;
            v->u = lines->coords[i].u;
            v->v = lines->coords[i].v;
            v->color = lines->colors[i].packed;
            v++;
        }
        if (closed) {
            v->x = lines->points->x;
            v->y = lines->points->y;
            v->z = z;
            v->u = lines->coords->u;
            v->v = lines->coords->v;
            v->color = lines->colors->packed;
        }
    } else {
        Plain *v = (Plain *)__th_get_polyvtx_buff_pt(total * sizeof(Plain));

        thPolygonEntries[thPolygonEntryCount].vertices = v;
        for (i = 0; i < count; i++) {
            v->x = lines->points[i].x;
            v->y = lines->points[i].y;
            v->z = z;
            v->color = lines->colors[i].packed;
            v++;
        }
        if (closed) {
            v->x = lines->points->x;
            v->y = lines->points->y;
            v->z = z;
            v->color = lines->colors->packed;
        }
    }
}

/* Copy a polygon's corners into the vertex buffer, with texture if it has one. */
void thPolygonEntryQuad(Prim *prim, s32 texture, s32 count, Args *args) {
    Source *src = args->source;
    f32 z = thDepthBias(args->depth);
    s32 i;

    prim->z = z;
    if (texture != 0) {
        TexVertex *out = __th_get_polyvtx_buff_pt(count * 0x18);

        prim->vertices = out;
        for (i = 0; i < count; i++, out++) {
            out->x = src->pos[i].x;
            out->y = src->pos[i].y;
            out->z = z;
            out->u = src->uv[i].u * 0.00392157f;
            out->v = src->uv[i].v * 0.00392157f;
            {
                u32 c = src->color[i].packed;

                out->color = ((c >> 1) & 0xFF000000) | (c & 0xFFFFFF);
            }
        }
        thPolygonInsetUV(texture, prim->vertices, count);
    } else {
        Vertex *out = __th_get_polyvtx_buff_pt(count << 4);

        prim->vertices = out;
        for (i = 0; i < count; i++, out++) {
            out->x = src->pos[i].x;
            out->y = src->pos[i].y;
            out->z = z;
            out->color = src->color[i].packed;
        }
    }
}
