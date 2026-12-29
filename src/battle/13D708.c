#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    f32 x;
    f32 z;
} Spot;

typedef struct {
    u8 unk0[0x90];
    Spot spots[5];
    s32 spot;
} TargetMenu;

typedef struct {
    u8 unk0[0x80];
    Vec position;
} Unit;

typedef struct {
    s32 kind;
    s32 timer;
    s32 step;
    Unit *unit;
} CameraShot;

typedef struct {
    u8 unk0[0x34];
    Vec target;
    u8 unk40[0x14];
    s32 roll;
    f32 distance;
} View;

extern TargetMenu *btlTargetMenu;

void BtlCmdMenuPointCamCb(View *view, CameraShot *shot) {
    Unit *unit;
    Vec *at;
    Spot *spot;
    f32 dx;
    f32 dz;
    f32 distance;
    f32 k;
    f32 total;

    if (shot->step == 0) {
        unit = shot->unit;
        spot = &btlTargetMenu->spots[btlTargetMenu->spot];
        at = &unit->position;
        dx = unit->position.x - spot->x;
        dz = at->z - spot->z;
        distance = njSqrt(dx * dx + dz * dz);
        k = distance / 320.0f;
        view->roll = 0;
        view->distance = distance * 0.5f + 640.0f;
        shot->step++;
        view->target.x = (spot->x * k + unit->position.x) / (k + 1.0f);
        view->target.z = (spot->z * k + at->z) / (k + 1.0f);
        view->target.y = 100.0f;
    }
}
