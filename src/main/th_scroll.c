/* The renderer: scrolls. */
#include "common.h"

typedef struct {
    u8 unk0[0x1C];
    f32 originX;
    f32 originY;
    u8 unk24[0x4];
    u16 scaled;
    u8 unk2A[0x2];
    f32 scaleX;
    f32 scaleY;
    f32 centreX;
    f32 centreY;
    u16 squashed;
    u8 unk3E[0x2];
    f32 pivotX;
    f32 pivotY;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
} View;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Vertex;

typedef struct {
    u16 tile;
    u16 cols;
    u16 rows;
    u16 unk6;
    u8 unk8[0x8];
    u32 *cells;
    f32 x;
    f32 y;
    u8 unk1C[0x8];
    f32 z;
    u8 unk28[0x48];
    s64 color;
} __attribute__((aligned(8))) Map;

typedef struct {
    u32 unk0;
    Vertex *buffer;
    u8 unk8[0x14];
    f32 z;
} Poly;

extern Vertex *__th_get_polyvtx_buff_pt(s32);
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;

void thScrollTransformPoint(View *view, f32 *px, f32 *py) {
    f32 x = (*px) - view->originX;
    f32 y = (*py) - view->originY;
    if (view->squashed == 1) {
        f32 k = ((view->a + view->b) + view->c) + view->d;
        x -= view->pivotX;
        x = (x * k) + view->pivotX;
        y -= view->pivotY;
        y = (y * k) + view->pivotY;
    }
    if (view->scaled == 1) {
        x -= view->centreX;
        y -= view->centreY;
        x *= view->scaleX;
        y *= view->scaleY;
        x += view->centreX;
        y += view->centreY;
    }
    *px = x;
    *py = y;
}

void thScrollMapVertices(Poly *poly, s32 *count, Map *map) {
    Vertex *buf;
    s32 tex;
    s32 nx;
    s32 ny;
    s32 yoff;
    s32 total;
    f32 xoff;
    f32 z;
    f32 outX;
    f32 outY;
    s32 i;
    s32 r;
    s32 j;
    s32 c;
    s32 n;
    s32 base;
    s32 at;
    f32 tile;
    f32 off;
    z = map->z;
    tex = *count;
    nx = 0; /* matching quirk */
    *count = 0;
    poly->z = z;
    n = 0;
    for (c = 0; c < (map->rows * map->cols); c++) {
        if ((map->cells[c] >> 16) == tex) {
            n += 2;
        }
    }
    total = n;
    off = 0.0f;
    nx = ((s32) (640.0f / (map->cols * map->tile))) + 2;
    ny = ((s32) (480.0f / (map->rows * map->tile))) + 2;
    n = total * (nx * ny);
    *count = n;
    buf = __th_get_polyvtx_buff_pt(n * sizeof(Vertex));
    poly->buffer = buf;
    base = 0;
    n = 0;
    tile = map->tile;
    xoff = ((f32) (((s32) map->x) % (map->cols * map->tile))) - njDisplayOffsetX;
    yoff = ((f32) (((s32) map->y) % (map->rows * map->tile))) - njDisplayOffsetY;
    for (j = 0; j < ny; j++) {
        s32 px = xoff;
        for (i = 0; i < nx; i++) {
            f32 y = yoff;
            for (r = 0; r < map->rows; r++) {
                f32 x = px;
                for (c = 0; c < map->cols; c++) {
                    at = (r * map->cols) + c;
                    if ((map->cells[at] >> 16) == tex) {
                        f32 u0;
                        f32 v0;
                        f32 u1;
                        f32 v1;
                        Vertex *v;
                        Vertex *out;
                        s32 k;
                        u0 = ((map->cells[at] >> 8) & 0xFF) / 255.0f;
                        v0 = (map->cells[at] & 0xFF) / 255.0f;
                        if (((c + 1) >= map->cols) || ((u1 = ((map->cells[at + 1] >> 8) & 0xFF) / 255.0f) == 0.0f)) {
                            u1 = 1.0f;
                        }
                        if ((r + 1) < map->rows) {
                            v1 = (map->cells[at + map->cols] & 0xFF) / 255.0f;
                            if (v1 == 0.0f) {
                                v1 = 1.0f;
                            }
                        } else {
                            v1 = v0 + (u1 - u0);
                        }
                        v = &buf[n];
                        out = v;
                        outX = x;
                        outY = y;
                        thScrollTransformPoint(map, &outX, &outY);
                        x += tile;
                        out->x = outX;
                        out->y = outY;
                        out->u = off + u0;
                        out->v = off + v0;
                        outX = x;
                        outY = y + tile;
                        thScrollTransformPoint(map, &outX, &outY);
                        out++;
                        out->x = outX;
                        out->y = outY;
                        out->u = off + u1;
                        out->v = off + v1;
                        for (k = 0; k < 2; k++) {
                            buf[n + k].z = z;
                            buf[n + k].color = map->color;
                        }
                        n += 2;
                        if (total == n - base) {
                            r = map->rows;
                            base += total;
                            c = map->cols;
                        }
                    } else {
                        x += tile;
                    }
                }
                y += tile;
            }
            px += map->cols * map->tile;
        }
        yoff += map->rows * map->tile;
    }
}
