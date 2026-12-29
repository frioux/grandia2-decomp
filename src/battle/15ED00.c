#include "common.h"
#include "slots.h"

#undef njCnkSetEasyLightColorFn
#define njCnkSetEasyLightColorFn ((void (*)(f32, f32, f32)) * (s32 *)njCnkSetEasyLightColorSlot)
#undef njSetConstantMaterialFn
#define njSetConstantMaterialFn ((s32 (*)(f32 *)) * (s32 *)njSetConstantMaterialSlot)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} Color;
typedef struct {
    f32 width;
    f32 height;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x10];
} Glyph;
typedef struct {
    u32 flags;
    void *model;
    Vec3f position;
    s32 angle[3];
} Object;

typedef struct {
    u8 unk0[0x80];
    Vec3f position;
} Actor;

typedef struct {
    u8 unk0[0x20];
    Vec3f position;
} CameraShot;

typedef struct {
    u8 unk0[0xC];
    f32 size;
    s32 angle;
    s32 time;
    s32 light;
    Vec3f points[32];
    u8 unk19C[8];
    void *object;
    void *textures;
    f32 flare;
} Effect;

typedef struct {
    u8 unk0[0x20];
} TexturePart;

extern u8 btlFxTexList[];
extern TexturePart btlMagicCircleSparkSprite;
extern Object *btlMagicCircleModel;
extern void *btlMagicCircleTextures;
extern Object *btlMagicCircleOuterModel;
extern CameraShot btlCameraShot;
extern void BtlSpriteDraw3d(Glyph *, TexturePart *, f32, f32, f32, f32);
extern void EnvLightSetPosition(s32, f32, f32, f32);
extern void EnvLightSetIntensity(s32, f32);

/* The glow on the ground under a unit, the sparks over it and its flare. */
void MagicCircleDraw(Effect *effect, Actor *target) {
    Vec3f *point = effect->points;
    Color color;
    Glyph glyph;
    Vec3f direction;
    s32 i;
    f32 size;

    size = (njCos(effect->time * 682.66669f) * 0.2f + 0.8f) * effect->size;
    njSetTexture(btlMagicCircleTextures);
    btlMagicCircleModel->position.x = btlMagicCircleOuterModel->position.x = target->position.x;
    btlMagicCircleModel->position.y = btlMagicCircleOuterModel->position.y = 0.02f;
    btlMagicCircleModel->angle[1] = effect->angle;
    btlMagicCircleModel->position.z = btlMagicCircleOuterModel->position.z = target->position.z;
    njCnkSetEasyLightColorFn(1.0f, 1.0f, 1.0f);
    njCnkSetEasyLightIntensity(0.0f, size);
    njCnkSetEasyLight(0.0f, 0.0f, 1.0f);
    njControl3D(0x120);
    color.g = color.b = color.a = 0.0f;
    color.r = size - 1.0f;
    njSetConstantMaterialFn(&color.r);
    njCnkEasyDrawObject(btlMagicCircleModel);
    njControl3D(0x100);
    color.r = color.g = color.b = color.a = 1.0f;
    njSetConstantMaterialFn(&color.r);
    njCnkSetEasyLightIntensity(size, 0.0f);
    njCnkEasyDrawObject(btlMagicCircleOuterModel);
    EnvLightSetPosition(effect->light, target->position.x, 0.0f, target->position.z);
    EnvLightSetIntensity(effect->light, size);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture(btlFxTexList);
    njQuadTextureStart(1);
    njSetQuadTexture(2, 0xFFFFFFFF);
    glyph.unk8 = 0;
    glyph.unkC = 0;
    for (i = 0; i < 32; i++, point++) {
        if (point->y < 320.0f) {
            if (point->y > 120.0f) {
                glyph.width = glyph.height = (320.0f - point->y) * 0.005f;
            } else {
                glyph.width = glyph.height = 1.0f;
            }
            BtlSpriteDraw3d(&glyph, &btlMagicCircleSparkSprite, point->x, point->y, point->z, 0.0f);
        }
    }
    njQuadTextureEnd();
    if (effect->flare > 0.0f) {
        njSetTexture(effect->textures);
        njCnkSetEasyMultiLight(3);
        njCnkSetEasyMultiLightSwitch(1, 0);
        njCnkSetEasyMultiAmbient(0.0f, 0.0f, 0.0f);
        direction.x = target->position.x - btlCameraShot.position.x;
        direction.y = target->position.y - btlCameraShot.position.y;
        direction.z = target->position.z - btlCameraShot.position.z;
        njUnitVector(&direction);
        njCnkSetEasyMultiLightColor(2, effect->flare * effect->size * 0.5f, effect->flare * effect->size * 0.5f,
            effect->flare * effect->size * 0.5f);
        njCnkSetEasyMultiLightPoint(2, target->position.x + direction.x * 4096.0f,
            target->position.y + direction.y * 4096.0f, target->position.z + direction.z * 4096.0f);
        njCnkSetEasyMultiLightRange(2, 8192.0f, 8192.0f);
        njCnkSetEasyMultiLightSwitch(2, 1);
        njCnkSetEasyMultiLightColor(3, effect->flare * effect->size * 0.5f, effect->flare * effect->size * 0.5f,
            effect->flare * effect->size * 0.5f);
        njCnkSetEasyMultiLightPoint(3, target->position.x - direction.x * 4096.0f,
            target->position.y - direction.y * 4096.0f, target->position.z - direction.z * 4096.0f);
        njCnkSetEasyMultiLightRange(3, 8192.0f, 8192.0f);
        njCnkSetEasyMultiLightSwitch(3, 1);
        njCnkSetEasyMultiLightMatrices();
        ((s32 (*)(void *)) * (s32 *)njCnkEasyMultiDrawObjectSlot)(effect->object);
    }
}
