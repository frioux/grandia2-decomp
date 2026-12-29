#include "common.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Node {
    u8 pad0[8];
    f32 *sphere;
    u8 padC[0x24];
    struct Node *child;
    struct Node *next;
    u8 pad38[2];
    u16 flags;
} Node;

typedef struct Cell {
    s32 count;
    struct Cell *next;
    Node *items[22];
} Cell;

typedef Cell *Row[18];

extern Row (*gMapPolyGrid)[18];

Cell *MapPolyGridAlloc(void);
f32 VuVecDot(Vec4 *, Vec4 *);

/* Files the nodes of a tree under the cells of the map's grid that their
 * spheres reach. */
void MapPolyGridAddModel(Node *n) {
    Vec4 at, d;
    f32 x, y, z, r, reach;
    s32 x0, x1, y0, y1, z0, z1, cr, cx, cy, cz;
    s32 i, j, k;
    Cell **cell;
    Cell *c, *next;

    do {
        if (n->sphere != 0) {
            x = n->sphere[2];
            y = n->sphere[3];
            z = n->sphere[4];
            r = n->sphere[5];
            reach = r + 866.03f;
            n->flags |= 1;
            cx = (s32)((x + 9000.0f) * 0.001f);
            cy = (s32)((y + 9000.0f) * 0.001f);
            cz = (s32)((z + 9000.0f) * 0.001f);
            cr = (s32)(r * 0.001f) + 1;
            reach *= reach;
            x0 = cx - cr;
            y0 = cy - cr;
            z0 = cz - cr;
            x1 = cx + cr;
            y1 = cy + cr;
            z1 = cz + cr;
            if (x0 < 0) {
                x0 = 0;
            }
            if (x1 > 17) {
                x1 = 17;
            }
            if (y0 < 0) {
                y0 = 0;
            }
            if (y1 > 17) {
                y1 = 17;
            }
            if (z0 < 0) {
                z0 = 0;
            }
            if (z1 > 17) {
                z1 = 17;
            }
            for (i = x0; i <= x1; i++) {
                for (j = y0; j <= y1; j++) {
                    for (k = z0; k <= z1; k++) {
                        at.x = i * 1000.0f + 500.0f - 9000.0f;
                        at.y = j * 1000.0f + 500.0f - 9000.0f;
                        at.z = k * 1000.0f + 500.0f - 9000.0f;
                        cell = &gMapPolyGrid[i][j][k];
                        d.x = at.x - x;
                        d.y = at.y - y;
                        d.z = at.z - z;
                        d.w = 0;
                        if (reach < VuVecDot(&d, &d)) {
                            continue;
                        }
                        next = *cell;
                        if (next == 0) {
                            next = MapPolyGridAlloc();
                            *cell = next;
                            if (next == 0) {
                                return;
                            }
                            c = next;
                            c->count = 1;
                            c->next = 0;
                            c->items[0] = n;
                        } else {
                            c = next;
                            while (c->next != 0) {
                                c = c->next;
                            }
                            if (c->count >= 22) {
                                next = MapPolyGridAlloc();
                                c->next = next;
                                if (next == 0) {
                                    return;
                                }
                                c = next;
                                c->count = 1;
                                c->next = 0;
                                c->items[0] = n;
                            } else {
                                c->items[c->count++] = n;
                            }
                        }
                    }
                }
            }
        }
        if (n->child != 0) {
            MapPolyGridAddModel(n->child);
        }
        n = n->next;
    } while (n != 0);
}
