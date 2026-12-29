#include "common.h"
#include "slots.h"

typedef struct {
    s32 id;
    u8 pad4[0x5C];
    u32 flags60;            /* +0x60 */
    u32 flags64;
    u8 pad68[0x18];
    f32 x, y, z;            /* +0x80 */
} Actor0012A5B0;

extern f32 btlUnitDustDistance[];
extern void PtclBtlDustSpawn(s32, Actor0012A5B0 *, f32, f32);
extern void BtlUnitPushApart(Actor0012A5B0 *, f32 *, f32 *);
extern void BtlUnitMoveClamped(Actor0012A5B0 *, f32, f32);

/* Walks an actor one step towards `angle`, raising dust on the ground. */
void BtlUnitMoveDir(Actor0012A5B0 *actor, s32 angle, s32 flags, f32 speed) {
    f32 push[2];

    njPushMatrixEx();
    if (!(actor->flags60 & 2) && actor->y <= 0.0f) {
        f32 *until = &btlUnitDustDistance[actor->id];

        if ((*until -= speed) < 0.0f) {
            if (actor->flags64 & 1) {
                PtclBtlDustSpawn(0x81, actor, actor->x, actor->z);
                *until = 100.0f;
            } else {
                PtclBtlDustSpawn(1, NULL, actor->x, actor->z);
                *until = 66.6f;
            }
        }
    }
    push[0] = push[1] = 0.0f;
    if (flags & 2) {
        BtlUnitPushApart(actor, &push[0], &push[1]);
    }
    if (flags & 1) {
        BtlUnitMoveClamped(actor, speed * njSin(angle) + push[0],
                      speed * njCos(angle) + push[1]);
    } else {
        actor->x += speed * njSin(angle) + push[0];
        actor->z += speed * njCos(angle) + push[1];
    }
    njPopMatrixEx();
}
