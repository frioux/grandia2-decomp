/* The renderer: filling a polygon entry's vertices. */
#include "th_render.h"

/* what the 2D drawing calls pass on: points, priority and attributes */
typedef struct {
    NJS_POINT2COL *points;
    f32 pri;
    u32 attr; /* 1: refused, 2: translucent */
} ThPoint2Args;

extern void *__th_get_polyvtx_buff_pt(u32);
extern void memcpy(void *, void *, u32);
extern ThPolygonEntry thPolygonEntries[];
extern s32 thPolygonEntryCount;
extern f32 thInvDepth(f32);
extern f32 thDepthBias(f32);
extern void scePrintf(const char *, ...);
extern void thPolygonInsetUV(void *, void *, s32);

/* Copy ready-made vertices into the vertex buffer. The untextured ones go to
 * the next queued entry, not to `entry`. */
void thPolygonEntryCopyVertices(ThPolygonEntry *entry, s32 textured, s32 count, void *vertices) {
    if (textured != 0) {
        s32 size = count * sizeof(NJS_TEXTURE_VTX);
        void *buffer = __th_get_polyvtx_buff_pt(size);

        entry->vertices = buffer;
        memcpy(buffer, vertices, size);
    } else {
        s32 size = count * sizeof(NJS_POLYGON_VTX);
        void *buffer = __th_get_polyvtx_buff_pt(size);

        thPolygonEntries[thPolygonEntryCount].vertices = buffer;
        memcpy(buffer, vertices, size);
    }
}

/* Queue a strip of lines through a run of points, closing it if asked. */
void thPolygonEntryLineStrip(ThPoint2Args *args, s32 textured, s32 count, s32 closed) {
    NJS_POINT2COL *lines = args->points;
    s32 total = count + (closed != 0);
    f32 z = thInvDepth(args->pri);
    u32 attr = args->attr;
    s32 i;

    thPolygonEntries[thPolygonEntryCount].z = z;
    if (attr & 2) {
        thPolygonEntries[thPolygonEntryCount].flags |= 0x10;
    } else if (attr & 1) {
        scePrintf(STR_003FDE80);
        for (;;) {
        }
    } else {
        thPolygonEntries[thPolygonEntryCount].flags |= 8;
    }
    if (textured) {
        NJS_TEXTURE_VTX *v = (NJS_TEXTURE_VTX *)__th_get_polyvtx_buff_pt(total * sizeof(NJS_TEXTURE_VTX));

        thPolygonEntries[thPolygonEntryCount].vertices = v;
        for (i = 0; i < count; i++) {
            v->x = lines->p[i].x;
            v->y = lines->p[i].y;
            v->z = z;
            v->u = lines->tex[i].tex.u;
            v->v = lines->tex[i].tex.v;
            v->col = lines->col[i].color;
            v++;
        }
        if (closed) {
            v->x = lines->p->x;
            v->y = lines->p->y;
            v->z = z;
            v->u = lines->tex->tex.u;
            v->v = lines->tex->tex.v;
            v->col = lines->col->color;
        }
    } else {
        NJS_POLYGON_VTX *v = (NJS_POLYGON_VTX *)__th_get_polyvtx_buff_pt(total * sizeof(NJS_POLYGON_VTX));

        thPolygonEntries[thPolygonEntryCount].vertices = v;
        for (i = 0; i < count; i++) {
            v->x = lines->p[i].x;
            v->y = lines->p[i].y;
            v->z = z;
            v->col = lines->col[i].color;
            v++;
        }
        if (closed) {
            v->x = lines->p->x;
            v->y = lines->p->y;
            v->z = z;
            v->col = lines->col->color;
        }
    }
}

/* Copy a polygon's corners into the vertex buffer, with texture if it has one. */
void thPolygonEntryQuad(ThPolygonEntry *entry, void *texture, s32 count, ThPoint2Args *args) {
    NJS_POINT2COL *src = args->points;
    f32 z = thDepthBias(args->pri);
    s32 i;

    entry->z = z;
    if (texture != 0) {
        NJS_TEXTURE_VTX *out = __th_get_polyvtx_buff_pt(count * sizeof(NJS_TEXTURE_VTX));

        entry->vertices = out;
        for (i = 0; i < count; i++, out++) {
            out->x = src->p[i].x;
            out->y = src->p[i].y;
            out->z = z;
            out->u = src->tex[i].tex.u * 0.00392157f;
            out->v = src->tex[i].tex.v * 0.00392157f;
            {
                u32 c = src->col[i].color;

                /* alpha is halved for the GS */
                out->col = ((c >> 1) & 0xFF000000) | (c & 0xFFFFFF);
            }
        }
        thPolygonInsetUV(texture, entry->vertices, count);
    } else {
        NJS_POLYGON_VTX *out = __th_get_polyvtx_buff_pt(count * sizeof(NJS_POLYGON_VTX));

        entry->vertices = out;
        for (i = 0; i < count; i++, out++) {
            out->x = src->p[i].x;
            out->y = src->p[i].y;
            out->z = z;
            out->col = src->col[i].color;
        }
    }
}
