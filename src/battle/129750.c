#include "common.h"

typedef struct {
    u8 hit[12];
    u8 pad0C[0x1C];
    f32 x;                  /* +0x28 */
    f32 z;                  /* +0x2C */
    f32 radius;             /* +0x30 */
    s32 angle;              /* +0x34 */
    s32 left;               /* +0x38 */
    s32 right;              /* +0x3C */
} Sweep00129750;

typedef struct {
    u8 pad0[0x70];
    f32 radius;             /* +0x70 */
    u8 pad74[0xC];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x1C8];
} Unit00129750;

extern Unit00129750 D_00161B18[];

/* Marks which way round a unit, and everything touching it, must be passed. */
void func_00129750(Sweep00129750 *sweep, s32 index, s32 side) {
    Unit00129750 *unit = &D_00161B18[index];
    s32 i;
    s32 angle;
    s32 half;
    s32 edge;
    Unit00129750 *other;

    if ((*(f32 (**)(f32))0x100A4C)(unit->x * unit->x + unit->z * unit->z) + unit->radius >= 900.0f) {
        if (side == 0) {
            sweep->left = 0xC000;
        } else {
            sweep->right = 0x4000;
        }
        return;
    }
    if (sweep->hit[index] == 1) {
        angle = ((s32)((*(f32 (**)(f32, f32))0x10190C)(unit->x - sweep->x, unit->z - sweep->z) * 65536.0 / 6.283184) - sweep->angle) & 0xFFFF;
        half = (s32)((*(f32 (**)(f32))0x101908)((unit->radius + sweep->radius) /
                                                (*(f32 (**)(f32))0x100A4C)((unit->x - sweep->x) * (unit->x - sweep->x) +
                                                                           (unit->z - sweep->z) * (unit->z - sweep->z))) *
                     65536.0 / 6.283184) & 0xFFFF;
        if (side == 0) {
            edge = (angle + half) & 0xFFFF;
            if (edge > 0xC000) {
                return;
            }
            if (sweep->left < edge) {
                sweep->left = edge;
            }
        } else {
            edge = (angle - half) & 0xFFFF;
            if (edge < 0x4000) {
                return;
            }
            if (edge < sweep->right) {
                sweep->right = edge;
            }
        }
    }
    sweep->hit[index] = 0;
    for (i = 0; i < 12; i++) {
        other = &D_00161B18[i];
        if (sweep->hit[i] != 0) {
            if ((*(f32 (**)(f32))0x100A4C)((other->x - unit->x) * (other->x - unit->x) +
                                           (other->z - unit->z) * (other->z - unit->z)) <
                unit->radius + other->radius + (sweep->radius + sweep->radius)) {
                func_00129750(sweep, i, side);
            }
        }
    }
}
