#include "common.h"

extern s8 D_00239804;

void *func_001DDB48(f32 *pos, f32 *move, f32 r);
void *func_001DD7A8(f32 *pos, f32 *move, f32 r);

/* Moves a sphere the way the current mode asks. */
void *func_001DE748(f32 *pos, f32 *move, f32 r) {
    s32 buf[4];

    switch (D_00239804) {
    case 0:
        return buf;
    case 1:
        return func_001DDB48(pos, move, r);
    case 2:
        return func_001DD7A8(pos, move, r);
    }
}
