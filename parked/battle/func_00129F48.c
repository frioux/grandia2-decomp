/* Parked: score 420 (levers). */
#include "common.h"

typedef struct {
    s32 id;
    u8 unk4[0x44];
    s32 state;
    u8 unk4C[0x18];
    s32 flags;
    u8 unk68[8];
    f32 radius;
    u8 unk74[0xC];
    f32 x;
    f32 y;
    f32 z;
    u8 unk8C[0x254 - 0x8C];
} Actor;

extern Actor D_00161B18[];

/* The push on an actor from the others that overlap it.
 * Parked: a first draft, far from matching. */
void func_00129F48(Actor *self, f32 *pushX, f32 *pushZ) {
    Actor *actor = D_00161B18;
    s32 i;
    *pushZ = 0.0f;
    *pushX = 0.0f;
    for (i = 0; i < 12; i++, actor++) {
        if (((actor->state >= 2) && (!(actor->flags & 4))) && (self->id != actor->id)) {
            f32 dx = self->x - actor->x;
            f32 dz = self->z - actor->z;
            f32 distance = (*((f32 (**)(f32)) 0x100A4C))((dx * dx) + (dz * dz)) - 10.0f;
            if (distance < (actor->radius + self->radius)) {
                if (distance <= 0.0f) {
                    *pushZ += 4.0f;
                } else {
                    *pushX += ((self->x - actor->x) / distance) * 4.0f;
                    *pushZ += ((self->z - actor->z) / distance) * 4.0f;
                }
            }
        }
    }
}
