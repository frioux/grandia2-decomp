/* score 120. The multiplications of the two distances are scheduled differently. */
#include "common.h"

typedef struct Body {
    s32 active;
    u8 pad4[4];
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
} Body;

typedef struct Figure {
    u8 pad0[8];
    Body *body;
    u8 padC[0x2E];
    u16 flags;
} Figure;

typedef struct Cell {
    s32 count;
    struct Cell *next;
    Figure *figures[1];
} Cell;

typedef Cell *Grid[18][18][18];

extern Grid *D_00238ED8;

void func_001DC430(Figure *, f32 *, f32);

/* Tries a sphere against the figures filed around its place. */
s32 func_001DC7C0(f32 *pos, f32 r) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];
    Cell *cell;
    double a;
    s32 unused[4]; /* the frame has room for it */

    a = x;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    if (a > 9000.0) {
        return 0;
    }
    a = y;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    if (a > 9000.0) {
        return 0;
    }
    a = z;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    if (a > 9000.0) {
        return 0;
    }
    cell = (*D_00238ED8)[(s32)((x + 9000.0f) * 0.001f)][(s32)((y + 9000.0f) * 0.001f)]
                        [(s32)((z + 9000.0f) * 0.001f)];
    if (cell == 0) {
        return -1;
    }
    for (; cell != 0; cell = cell->next) {
        Figure **p = cell->figures;
        Figure **end = p + cell->count;

        while (p < end) {
            Figure *f = *p++;

            if (f->flags & 1) {
                Body *b = f->body;

                if (b != 0 && b->active != 0) {
                    f32 dx = b->x - x;
                    f32 dy = b->y - y;
                    f32 dz = b->z - z;
                    f32 d = dx * dx + dy * dy + dz * dz;
                    f32 reach = b->radius + r;

                    if (!(reach * reach + r < d)) {
                        func_001DC430(f, pos, r);
                    }
                }
            }
        }
    }
}
