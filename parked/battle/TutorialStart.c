/* Parked: score 1570. */
#include "common.h"
#include "battle.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    f32 unk14;
    f32 unk0;
    u8 unk8[8];
    f32 unk10;
    f32 unk4;
    u32 unk20;
    s32 unk18;
    u32 unk1C;
    u32 unk24;
    u32 unk28;
} Gauge;

typedef struct {
    s32 unk0;
    Vec points[3];
} Shape;

typedef struct {
    s32 state;
    s32 value;
    s32 unkC;
    s32 unk1C;
    s32 unk4;
    s32 unk8;
    s32 unk18;
    s32 unk10;
    s32 unk20;
    u8 unk24[4];
    f32 x;
    f32 y;
    s32 unk30;
    u8 unk34[0x48];
    Gauge gauge;
    Shape shape;
} Hud;

extern Hud *D_00170900;

void TutorialStart(void) {
    Hud *hud = D_00170900;
    Gauge *gauge;
    Shape *shape;
    f32 top;

    hud->y = 64.0f;
    hud->x = 60.0f;
    hud->gauge.unk0 = 520.0f;
    gauge = &hud->gauge;
    hud->state = 1;
    hud->unk20 = 8;
    hud->unk4 = 0;
    hud->unkC = 0;
    hud->unk10 = 0;
    hud->unk1C = 8;
    hud->unk30 = 0;
    hud->unk8 = 0;
    hud->value = hud->unk18;
    gauge->unk10 = 0;
    top = gauge->unk10;
    gauge->unk1C = 0xE0000020;
    gauge->unk24 = 0xA04020A0;
    gauge->unk20 = 0xE0000020;
    gauge->unk4 = 86.0f;
    gauge->unk14 = -1.15f;
    gauge->unk18 = 0;
    gauge->unk28 = 0xA04020A0;
    shape = &hud->shape;
    shape->points[0].z = top;
    shape->points[1].x = 240.0f;
    shape->points[1].y = top;
    shape->points[1].z = 320.0f;
    shape->points[0].y = 320.0f;
    shape->points[2].x = 240.0f;
    shape->points[0].x = 0;
    shape->points[2].y = 400.0f;
    shape->points[2].z = 400.0f;
}
