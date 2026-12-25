#include "common.h"

extern s32 UnitPartPosition(s32, s32);

typedef struct {
    u8 pad0[0x24];
    s32 start[3];
    f32 startSpin;
    u8 pad34[0x18];
    s32 current[3];
    f32 spin;
} Drifter;

typedef struct {
    u8 pad0[8];
    s32 step;
    s32 *target;
} DrifterState;

void func_00151E40(Drifter *obj, DrifterState *state) {
    s32 x;

    UnitPartPosition(*state->target, 1);
    if (state->step == 0) {
        obj->current[0] = obj->start[0];
        obj->current[1] = obj->start[1];
        obj->current[2] = obj->start[2];
        obj->spin = obj->startSpin;
        state->step++;
    }
    x = obj->current[0];
    obj->spin += 0.25f;
    if (x > 0x1000) {
        obj->current[0] = x - 4;
    }
    obj->current[1] += 8;
}
