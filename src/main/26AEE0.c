#include "common.h"

typedef struct {
    f32 x, y;
} Pos;

typedef struct {
    s16 u, v;
} Uv;

typedef union {
    u32 rgba;
    f32 f;
} Color;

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
    f32 x, y, z, u, v;
    u32 color;
} TexVertex;

typedef struct {
    f32 x, y, z;
    u32 color;
} Vertex;

typedef struct {
    s32 unk0;
    void *vertices;
    u8 pad8[0x14];
    f32 z;
} Prim;

extern f32 thDepthBias(f32);
extern void *__th_get_polyvtx_buff_pt(s32);
extern void thPolygonInsetUV(s32, void *, s32);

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
                u32 c = src->color[i].rgba;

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
            out->color = src->color[i].rgba;
        }
    }
}
