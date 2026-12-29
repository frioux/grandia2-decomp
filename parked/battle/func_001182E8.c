/* Parked: score 10. The root is loaded into a2 on the disc, into a1 here. */
#include "common.h"
#include "slots.h"

typedef struct Root001182E8 {
    u8 pad0[0x2C];
    void *child;
} Root001182E8;

typedef struct {
    s32 id;
    s32 flying;
    u8 pad8[0x18];
    Root001182E8 *root;
    u8 pad24[4];
    s32 motion;
    u8 pad2C[0xC];
    f32 frame;
    u8 pad3C[0x44];
    f32 x;
    f32 y;
    f32 z;
    u8 pad8C[0x18];
    s32 rx;
    s32 ry;
    s32 rz;
    u8 padB0[4];
    f32 sx;
    f32 sy;
    f32 sz;
} Unit001182E8;

extern s32 btlUnitSpheresValid[];
extern f32 *btlUnitSpheres[];
extern f32 *ModelTreeCalcSpheres(void *, f32 *);


void UnitPartsUpdate(Unit001182E8 *unit) {
    f32 *p;
    f32 *trail;
    f32 *end;

    if (unit->flying != 0) {
        p = btlUnitSpheres[unit->id];
        *p++ = unit->x;
        *p++ = unit->y;
        *p++ = unit->z;
        *p++ = 0.0f;
        *p++ = unit->x;
        *p++ = unit->y;
        *p++ = unit->z;
        p[4] = -1.0f;
        *p = 0.0f;
    } else {
        ((void (*)(s32, f32)) *(s32 *)njSetCnkMotionSlot)(unit->motion, unit->frame);
        ((s32 (*)(void)) *(s32 *)njPushMatrixExSlot)();
        ((void (*)(s32)) *(s32 *)njUnitMatrixSlot)(0);
        ((void (*)(s32, f32, f32, f32)) *(s32 *)njTranslateSlot)(0, unit->x, unit->y, unit->z);
        ((void (*)(s32, s32, s32, s32)) *(s32 *)njRotateXYZSlot)(0, unit->rx, unit->ry, unit->rz);
        ((void (*)(s32, f32, f32, f32)) *(s32 *)njScaleSlot)(0, unit->sx, unit->sy, unit->sz);
        ((void (*)(void)) *(s32 *)njCnkNextMotionNodeSlot)();
        trail = btlUnitSpheres[unit->id];
        end = trail;
        *trail++ = unit->x;
        end += 4;
        *trail++ = unit->y;
        *trail++ = unit->z;
        *trail = 0.0f;
        end = ModelTreeCalcSpheres(unit->root->child, end);
        end[3] = -1.0f;
        ((void (*)(void)) *(s32 *)njPopMatrixExSlot)();
    }
    btlUnitSpheresValid[unit->id] = 1;
}
