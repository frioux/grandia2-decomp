/* Parked: score 270. Camera between a unit and its place; two float registers are exchanged. */
#include "common.h"
#include "battle.h"

typedef struct {
    f32 x, z;
} Spot13D708;

typedef struct {
    u8 pad0[0x90];
    Spot13D708 spots[5];
    s32 spot;
} Field13D708;

typedef struct {
    u8 pad0[0x80];
    f32 position[3];
} Unit13D708;

typedef struct {
    u8 pad0[8];
    s32 step;
    Unit13D708 *unit;
} Shot13D708;

typedef struct {
    u8 pad0[0x34];
    f32 target[3];
    u8 pad40[0x14];
    f32 roll;
    f32 distance;
} View13D708;

extern Field13D708 *D_001703A0;

/* Aims the view between a unit and the place on the field it belongs to. */
void func_0013D708(View13D708 *view, Shot13D708 *shot) {
    if (shot->step == 0) {
        Unit13D708 *unit = shot->unit;
        Spot13D708 *spot = &D_001703A0->spots[D_001703A0->spot];
        f32 *at = unit->position;
        f32 dx = unit->position[0] - spot->x;
        f32 dz = at[2] - spot->z;
        f32 distance = (*(f32 (**)(f32))0x100A4C)(dx * dx + dz * dz);
        f32 k;

        view->roll = 0.0f;
        view->distance = distance * 0.5f + 640.0f;
        shot->step++;
        k = distance / 320.0f;
        view->target[0] = (spot->x * k + at[0]) / (k + 1.0f);
        view->target[1] = 100.0f;
        view->target[2] = (at[2] + spot->z * k) / (k + 1.0f);
    }
}
