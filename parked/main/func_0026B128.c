/* score 1270: a real version. */
#include "common.h"

#pragma cc 991111-01
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Vertex;
typedef struct  {
    u16 tile;
    u16 cols;
    u16 rows;
    u16 unk6;
    u8 pad8[8];
    u32 *cells;
    f32 x;
    f32 y;
    u8 pad1C[8];
    f32 z;
    u8 pad28[0x48];
    s64 color;
} Map;
typedef struct  {
    u32 unk0;
    Vertex *buffer;
    u8 pad8[0x14];
    f32 z;
} Poly;
typedef struct  {
    f32 x;
    f32 y;
} Point;
extern Vertex *__th_get_polyvtx_buff_pt(s32);
extern void thScrollTransformPoint();
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;

void thScrollMapVertices(Poly *poly, s32 *count, Map *map) {
    s32 nx;
    s32 ny;
    s32 yoff;
    s32 total;
    f32 xoff;
    f32 z;
    Point p;
    Vertex *buf;
    s32 tex;
    s32 i;
    s32 j;
    s32 r;
    s32 c;
    s32 n;
    s32 base;
    f32 tile;
    f32 off;
    u16 temp_new;
    z = map->z;
    tex = *count;
    *count = 0;
    n = 0;
    poly->z = z;
    for (i = 0; i < (map->rows * map->cols); i++) {
        if ((map->cells[i] >> 16) == tex) {
            n += 2;
        }
    }
    total = n;
    off = 0.0f;
    nx = ((s32) (640.0f / (map->cols * map->tile))) + 2;
    ny = ((s32) (480.0f / (map->rows * map->tile))) + 2;
    n = total * (nx * ny);
    *count = n;
    base = 0;
    temp_new = n * (sizeof(Vertex));
    buf = __th_get_polyvtx_buff_pt(temp_new);
    poly->buffer = buf;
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
                    s32 at = (r * map->cols) + c;
                    if ((map->cells[at] >> 16) == tex) {
                        f32 u0;
                        f32 v0;
                        f32 u1;
                        f32 v1;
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
                        out = &buf[n];
                        p.x = x;
                        do {
                        }
                        while (0);
                        p.y = y;
                        thScrollTransformPoint(map, &p.x, &p.y);
                        x += tile;
                        out[0].x = p.x;
                        out[0].y = p.y;
                        out[0].u = off + u0;
                        out[0].v = off + v0;
                        p.y = y + tile;
                        thScrollTransformPoint(map, &p.x, &p.y, 0);
                        out[1].x = p.x;
                        p.x = x;
                        out[1].y = p.y;
                        out[1].u = off + u1;
                        out[1].v = off + v1;
                        for (k = 0; k < 2; k++) {
                            out->z = z;
                            out->color = map->color;
                            out++;
                        }
                        n += 2;
                        if ((n - base) == total) {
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
