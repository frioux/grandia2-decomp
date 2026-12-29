/* Parked: score 1534. The glow, particles and flare of a skill; the first block loads the meshes in another order. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} Color;
typedef struct  {
    f32 width;
    f32 height;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x10];
} Glyph;
typedef struct  {
    u8 unk0[8];
    f32 x;
    f32 y;
    f32 z;
    u8 unk14[4];
    s32 texture;
} Mesh;
typedef struct  {
    u8 unk0[0x80];
    Vec position;
} Actor;
typedef struct  {
    u8 unk0[0x20];
    Vec position;
} Camera;
typedef struct  {
    u8 unk0[0xC];
    f32 size;
    s32 texture;
    s32 time;
    s32 sound;
    Vec points[32];
    u8 unk19C[8];
    void *model;
    void *image;
    f32 flare;
} Effect;
typedef struct  {
    u8 unk0[0x20];
} Sprite;
extern u8 btlFxTexList[];
extern Sprite D_0016C1A0;
extern Camera btlCameraShot;
extern void BtlSpriteDraw3d(Glyph *, Sprite *, f32, f32, f32, f32);
extern void EnvLightSetPosition(s32, f32, f32, f32);
extern void EnvLightSetIntensity(s32, f32);

void MagicCircleDraw(Effect *effect, Actor *target) {
    Vec *point = effect->points;
    Color color;
    Glyph glyph;
    Vec direction;
    s32 i;
    f32 size = ((((f32 (*)()) (*((s32 *) 0x100598)))((s32) (effect->time * 682.66669f), 0) * 0.2f) + 0.8f) * effect->size;
    Mesh *a;
    Mesh *b;
    i = 0x1F;
    ((void (*)(void *)) (*((s32 *) 0x100A14)))(*((void **) 0x17096C));
    a = *((Mesh **) 0x170970);
    b = *((Mesh **) 0x170968);
    b->x = a->x = target->position.x;
    a->y = (b->y = 0.02f);
    b->texture = effect->texture;
    b->z = a->z = target->position.z;
    ((void (*)(Mesh *, f32, f32, f32)) (*((s32 *) 0x1004DC)))(a, 1.0f, 1.0f, 1.0f);
    ((void (*)(f32, f32)) (*((s32 *) 0x1004E0)))(0.0f, size);
    ((void (*)(f32, f32, f32)) (*((s32 *) 0x1004D8)))(0.0f, 0.0f, 1.0f);
    ((void (*)(s32)) (*((s32 *) 0x100594)))(0x120);
    color.g = (color.b = (color.a = 0.0f));
    color.r = size - 1.0f;
    ((void (*)(Color *)) (*((s32 *) 0x100980)))(&color);
    ((s32 (*)()) (*((s32 *) 0x100478)))();
    ((void (*)(s32)) (*((s32 *) 0x100594)))(0x100);
    color.r = 1.0f;
    color.b = 1.0f;
    color.g = 1.0f;
    color.a = 1.0f;
    ((void (*)(Color *)) (*((s32 *) 0x100980)))(&color);
    ((void (*)(f32, f32)) (*((s32 *) 0x1004E0)))(size, 0.0f);
    ((void (*)()) (*((s32 *) 0x100478)))();
    EnvLightSetPosition(effect->sound, target->position.x, 0.0f, target->position.z);
    EnvLightSetIntensity(effect->sound, size);
    ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(0, 8);
    ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(1, 0xA);
    ((void (*)(void *)) (*((s32 *) 0x100A14)))(btlFxTexList);
    ((s32 (*)(s32)) (*((s32 *) 0x100884)))(1);
    glyph.unk8 = 0;
    glyph.unkC = 0;
    ((void (*)(s32, u32)) (*((s32 *) 0x1009F4)))(2, 0xFFFFFFFF);
    do {
        if (point->y < 320.0f) {
            if (point->y > 120.0f) {
                glyph.height = (glyph.width = (320.0f - point->y) * 0.005f);
            } else {
                glyph.height = 1.0f;
                glyph.width = 1.0f;
            }
            BtlSpriteDraw3d(&glyph, &D_0016C1A0, point->x, point->y, point->z, 0.0f);
        }
        point++;
    }
    while ((--i) >= 0);
    ((void (*)(void)) (*((s32 *) 0x100880)))();
    if (effect->flare > 0.0f) {
        f32 half;
        ((void (*)(void *)) (*((s32 *) 0x100A14)))(effect->image);
        ((void (*)(s32)) (*((s32 *) 0x1004E8)))(3);
        ((void (*)(s32, s32)) (*((s32 *) 0x1004FC)))(1, 0);
        ((void (*)(f32, f32, f32)) (*((s32 *) 0x1004E4)))(0.0f, 0.0f, 0.0f);
        direction.x = target->position.x - btlCameraShot.position.x;
        direction.y = target->position.y - btlCameraShot.position.y;
        direction.z = target->position.z - btlCameraShot.position.z;
        ((void (*)(Vec *)) (*((s32 *) 0x100AA4)))(&direction);
        half = (effect->flare * effect->size) * 0.5f;
        ((void (*)(s32, f32, f32, f32)) (*((s32 *) 0x1004EC)))(2, half, half, half);
        ((void (*)(s32, f32, f32, f32)) (*((s32 *) 0x1004F4)))(2, target->position.x + (direction.x * 4096.0f), target->position.y + (direction.y * 4096.0f), target->position.z + (direction.z * 4096.0f));
        ((void (*)(s32, f32, f32)) (*((s32 *) 0x1004F8)))(2, 8192.0f, 8192.0f);
        ((void (*)(s32, s32)) (*((s32 *) 0x1004FC)))(2, 1);
        half = (effect->flare * effect->size) * 0.5f;
        ((void (*)(s32, f32, f32, f32)) (*((s32 *) 0x1004EC)))(3, half, half, half);
        ((void (*)(s32, f32, f32, f32)) (*((s32 *) 0x1004F4)))(3, target->position.x - (direction.x * 4096.0f), target->position.y - (direction.y * 4096.0f), target->position.z - (direction.z * 4096.0f));
        ((void (*)(s32, f32, f32)) (*((s32 *) 0x1004F8)))(3, 8192.0f, 8192.0f);
        ((void (*)(s32, s32)) (*((s32 *) 0x1004FC)))(3, 1);
        ((void (*)(void)) (*((s32 *) 0x1004F0)))();
        ((void (*)(void *)) (*((s32 *) 0x100490)))(effect->model);
    }
}
