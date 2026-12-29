/* score 4495. The row and layer bounds are kept in registers here and on the stack on the disc. */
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
    s32 x0, x1, y0, y1, z0, z1, cr;
    s32 i, j, k;

    do {
        if (n->sphere != 0) {
            x = n->sphere[2];
            y = n->sphere[3];
            z = n->sphere[4];
            r = n->sphere[5];
            reach = r + 866.03f;
            n->flags |= 1;
            x0 = (s32)((x + 9000.0f) * 0.001f);
            cr = (s32)(r * 0.001f) + 1;
            y0 = (s32)((y + 9000.0f) * 0.001f);
            z0 = (s32)((z + 9000.0f) * 0.001f);
            x1 = x0 + cr;
            y1 = y0 + cr;
            z1 = z0 + cr;
            x0 -= cr;
            y0 -= cr;
            z0 -= cr;
            reach *= reach;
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
                        Cell **cell;
                        Cell *c;

                        at.x = i * 1000.0f + 500.0f - 9000.0f;
                        at.y = j * 1000.0f + 500.0f - 9000.0f;
                        at.z = k * 1000.0f + 500.0f - 9000.0f;
                        d.x = at.x - x;
                        d.y = at.y - y;
                        d.z = at.z - z;
                        d.w = 0;
                        if (VuVecDot(&d, &d) > reach) {
                            continue;
                        }
                        cell = &gMapPolyGrid[i][j][k];
                        if (*cell == 0) {
                            c = *cell = MapPolyGridAlloc();
                        } else {
                            c = *cell;
                            while (c->next != 0) {
                                c = c->next;
                            }
                            if (c->count < 22) {
                                c->items[c->count++] = n;
                                continue;
                            }
                            c = c->next = MapPolyGridAlloc();
                        }
                        if (c == 0) {
                            return;
                        }
                        c->items[0] = n;
                        c->count = 1;
                        c->next = 0;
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
