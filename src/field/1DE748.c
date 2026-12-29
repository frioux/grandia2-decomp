#include "common.h"

extern s8 gFieldCollisionMode;

void *MapSphereMoveByHeight(f32 *pos, f32 *move, f32 r);
void *MapCollMove(f32 *pos, f32 *move, f32 r);

/* Moves a sphere the way the current mode asks. */
void *MapSphereMove(f32 *pos, f32 *move, f32 r) {
    s32 buf[4];

    switch (gFieldCollisionMode) {
    case 0:
        return buf;
    case 1:
        return MapSphereMoveByHeight(pos, move, r);
    case 2:
        return MapCollMove(pos, move, r);
    }
}
