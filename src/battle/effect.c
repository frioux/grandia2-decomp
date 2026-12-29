/* The battle's effects: loading and running the screen-wide one, and the magic
 * circle under each casting unit. */
#include "common.h"
#include "btl_effect.h"
#include "slots.h"

typedef ActorVec Vec3f;

#define mReleaseTexture (((s32 (**)(void *))njReleaseTextureSlot)[0])

#undef njCosFn
#define njCosFn ((f32 (*)(s32)) * (s32 *)njCosSlot)
#undef syRandFn
#define syRandFn ((s32 (*)(void)) * (s32 *)syRandSlot)
#undef njCnkSetEasyLightColorFn
#define njCnkSetEasyLightColorFn ((void (*)(f32, f32, f32)) * (s32 *)njCnkSetEasyLightColorSlot)
#undef njSetConstantMaterialFn
#define njSetConstantMaterialFn ((s32 (*)(f32 *)) * (s32 *)njSetConstantMaterialSlot)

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
    ActorVec position;
    s32 angle[3];
} Object;

typedef struct {
    u8 unk0[0x20];
    ActorVec position;
} CameraShot;

typedef struct {
    u8 unk0[0x20];
} TexturePart;

extern Actor btlUnits[];
extern s32 btlPhase;
extern void *btlReadBuffer;
extern u8 btlFxTexList[];
extern TexturePart btlMagicCircleSparkSprite;
extern Object *btlMagicCircleModel;
extern Object *btlMagicCircleOuterModel;
extern CameraShot btlCameraShot;
extern void BtlSpriteDraw3d(Glyph *, TexturePart *, f32, f32, f32, f32);
extern void BtlLightFadeStart(s32, s32, s32, f32);
extern s32 (*ModuleEntry(void *))(void *);
extern void DrawViewSet(s32);
extern void BattleFree(void *);
extern void EnvLightFree(s32 handle);
extern s32 EnvLightAlloc(s32 mask);
extern void EnvLightSetColor(s32 handle, f32 a, f32 b, f32 c, f32 d);
extern void EnvLightSetRange(s32 handle, f32 a, f32 b);
extern void EnvLightSetPosition(s32, f32, f32, f32);
extern void EnvLightSetIntensity(s32, f32);
extern void UnitEffectSetState(s32, s32);
extern void UnitEffectUpdate(MagicCircle *, Actor *);
extern void MagicCircleDraw(MagicCircle *, Actor *);
extern s32 BtlCaptionIsClosed(void);
extern s32 SePlay(s32, ActorVec *);
extern void ModelTreeScrollUv(CircleModel *, s32, s32);

void UnitEffectAssetsLoad(void *pack) {
    u8 *stream;
    void *textures;

    stream = PackEntry(pack, 5);
    btlMagicCircleTextures = BtlChunkUnpackAlloc(&stream);
    btlMagicCircleModel = BtlChunkUnpackAlloc(&stream);
    *(u32 *)btlMagicCircleModel &= ~7;
    stream = PackEntry(pack, 6);
    btlMagicCircleOuterModel = BtlChunkUnpackAlloc(&stream);
    textures = btlMagicCircleTextures;
    *(u32 *)btlMagicCircleOuterModel &= ~7;
    BtlTexListLoadPack(pack, textures);
}

void EffectInit(void) {
    s32 i;

    btlEffects.state = 0;
    btlEffects.run = 0;
    btlEffects.draw = 0;
    for (i = 11; i >= 0; i--) {
        unitEffects[11 - i] = 0;
    }
}

void UnitEffectAssetsRelease(void) {
    mReleaseTexture(btlMagicCircleTextures);
}

void EffectLoad(s32 effect, s32 arg, f32 value) {
    if (btlEffects.state != 0) {
        return;
    }
    if (effect == 0) {
        effect = 1;
    }
    if ((u32)effect < 0x81) {
        btlEffects.state = 1;
        btlEffects.value = value;
        btlEffects.arg = arg;
        btlEffects.number = effect;
        btlEffects.step = 0;
        btlEffects.draw = 0;
        btlEffects.run = 0;
        if (effect < 0x3D) {
            ArchiveReadAsync(1, effect + 0x42, 0);
        } else {
            ArchiveReadAsync(1, effect + 6, 0);
        }
    }
}

void EffectAdvanceStep(void) {
    btlEffects.step++;
}

/* Runs the screen-wide effect once it has loaded, then the units' own effects. */
void EffectUpdate(void) {
    ScreenEffect *effect = &btlEffects;
        s32 i;
    MagicCircle **slot;

    if (btlEffects.state != 0) {
        if (btlEffects.state == 1) {
            if (ArchiveReadAsync(0, 0, 0) != 0) {
                s32 (*run)(void *);

                effect->module = btlReadBuffer;
                BtlLightFadeStart(effect->arg, 1, 0x20, 0.0f);
                FlushCache(0);
                FlushCache(0);
                FlushCache(2);
                run = ModuleEntry(effect->module);
                FlushCache(0);
                FlushCache(2);
                effect->run = (s32 (*)(void *))run(effect);
                btlEffects.state = 2;
            }
        } else if (btlEffects.state == 2) {
            if (effect->run != NULL) {
                ((void (*)(void *))effect->run)(effect);
            }
            effect->frames++;
        }
        if (effect->state == 0) {
            BtlLightFadeStart(0, 0, 0x20, 0.0f);
            BattleFree(effect->module);
        }
    }
    slot = unitEffects;
    for (i = 0; i < 12; i++, slot++) {
        if (*slot != NULL) {
            UnitEffectUpdate(*slot, &btlUnits[i]);
            if ((*slot)->state == 0) {
                EnvLightFree((*slot)->light);
                BattleFree(*slot);
                *slot = NULL;
            }
        }
    }
}

/* Draws the running effect and the units' own effects over the scene. */
void ScreenEffectDraw(void) {
    ScreenEffect *effect = &btlEffects;
    f32 colour[4];
    s32 i;
    if (effect->draw != 0) {
        effect->draw(effect);
    }
    (*((s32 (**)(void)) njFogDisableSlot))();
    for (i = 0; i < 12; i++) {
        if (unitEffects[i] != 0) {
            MagicCircle *object;
            /* matching quirk */
            do {
            } while (0);
            object = unitEffects[i];
            if ((btlUnits[i].visible & 1) && (btlUnits[i].fade > 0.0f) && (btlUnits[i].position.y <= 0.0f)) {
                MagicCircleDraw(object, &btlUnits[i]);
            }
        }
    }
    colour[0] = colour[1] = colour[2] = colour[3] = 1.0f;
    njSetConstantMaterial(colour);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    DrawViewSet(0);
    (*((s32 (**)(void)) njFogEnableSlot))();
}

void UnitEffectSetState(s32 slot, s32 command) {
    MagicCircle *circle;
    ActorVec *point;
    s32 i;

    if (unitEffects[slot] != 0) {
        circle = unitEffects[slot];
        if (command == 1) {
            if (circle->state == command) {
                return;
            }
            EnvLightFree(circle->light);
            if (circle->model != 0) {
                mReleaseTexture(circle->textures);
                BattleFree(circle->model);
                BattleFree(circle->textures);
                circle->model = 0;
            }
        }
    } else {
        if (command != 1) {
            return;
        }
        circle = unitEffects[slot] = BattleAlloc(sizeof(MagicCircle));
    }
    circle->state = command;
    circle->time = 0;
    circle->step = 0;
    if (command == 1) {
        circle->fade = 0;
        circle->counter = 0;
        circle->next = 0;
        circle->timer = 0;
        circle->light = EnvLightAlloc((0xFFFF - (command << slot)) | 0x10000);
        EnvLightSetColor(circle->light, 1.0f, 2.0f, 2.0f, 1.5f);
        EnvLightSetRange(circle->light, 128.0f, 512.0f);
        point = circle->particles;
        for (i = 0; i < 32; i++, point++) {
            point->y = 320.0f;
        }
        circle->model = 0;
        circle->flare = 0;
    }
}

static inline void Destroy(MagicCircle *circle) {
    circle->state = 0;
    if (circle->model != 0) {
        ((void (*)(void *)) * (s32 *)njReleaseTextureSlot)(circle->textures);
        BattleFree(circle->model);
        BattleFree(circle->textures);
        circle->model = 0;
    }
}

void UnitEffectUpdate(MagicCircle *circle, Actor *actor) {
    u8 image[0x30];
    u8 *cursor;
    u32 *buffer;
    CircleModel *model;
    f32 t;
    ActorVec *particle;
    s32 i;

    switch (circle->state) {
    case 1:
        if (actor->turnPhase < 2 || btlPhase != 0x80) {
            UnitEffectSetState(actor->index, 5);
        }
        if (circle->fade < 1.0f) {
            circle->fade += 0.0625f;
        }
        circle->counter++;
        if (circle->counter >= 0x60) {
            circle->counter = 0;
        }
        break;
    case 2:
        if (circle->fade < 1.0f) {
            circle->fade += 0.0625f;
        }
        if (circle->step < 2) {
            circle->counter++;
            if (circle->counter >= 0x60) {
                circle->counter = 0;
            }
            if (!BtlCaptionIsClosed()) {
                return;
            }
            switch (circle->step) {
            case 0:
                buffer = ((u32 * (*)(s32)) * (s32 *)memAllocSlot)(0x80000);
                *buffer = 0;
                ((void (*)(u8 *, u32 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                    image, buffer, 0x902, 0x200, 0x200);
                circle->list.count = 1;
                circle->list.names = &circle->name;
                ((s32 (*)(void *, u8 *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                    &circle->name, image, 0x110, 0x40800000);
                ((s32 (*)(void *)) * (s32 *)njLoadTextureSlot)(&circle->list);
                ((void (*)(u32 *)) * (s32 *)memFreeSlot)(buffer);
                circle->step++;
            case 1:
                if (ArchiveReadAsync(2, 2, 0)) {
                    cursor = PackEntry(btlReadBuffer, 0);
                    circle->textures = BtlChunkUnpackAlloc(&cursor);
                    model = BtlChunkUnpackAlloc(&cursor);
                    model->position.x = actor->position.x;
                    model->position.y = 0;
                    model->flags &= ~7;
                    model->position.z = actor->position.z;
                    circle->model = model;
                    model->scale = 0;
                    BtlTexListLoadPack(btlReadBuffer, circle->textures);
                    circle->time = 0;
                    BattleFree(btlReadBuffer);
                    circle->step++;
                    SePlay(0x1C, 0);
                    actor->step = 0;
                    actor->state++;
                    ((s32 (*)(void *)) * (s32 *)njReleaseTextureSlot)(&circle->list);
                }
                break;
            }
        } else {
            if (circle->counter <= 0) {
                circle->counter -= 2;
            } else {
                circle->counter += 2;
            }
            if ((u32)circle->counter >= 0x60) {
                circle->counter = 0;
            }
            if (circle->time >= 9) {
                t = circle->time - 8;
                if (t <= 16.0f) {
                    f32 g = t * 0.0625f;

                    circle->flare = g * g * 0.5f;
                } else if (t <= 32.0f) {
                    f32 g = (32.0f - t) * 0.0625f;

                    circle->flare = 1.0f - g * g * 0.5f;
                }
                if (t <= 24.0f) {
                    f32 g = t * (1.0f / 24.0f);

                    circle->model->scale = g * g * 0.5f;
                } else if (t <= 48.0f) {
                    f32 g = (48.0f - t) * (1.0f / 24.0f);

                    circle->model->scale = 1.0f - g * g * 0.5f;
                }
            }
            if (circle->counter == 0 && circle->time >= 0x38) {
                UnitEffectSetState(actor->index, 3);
            }
        }
        break;
    case 3:
        if (circle->fade < 1.0f) {
            circle->fade += 0.0625f;
        }
        break;
    case 4:
        if (circle->time < 0x19) {
            if (circle->time == 0x18) {
                circle->fade = 0.0f;
            } else {
                f32 g = njCosFn(circle->time * (65536.0f / 48.0f));
                f32 t = circle->time * (1.0f / 24.0f);

                circle->flare = g * 0.5f + 0.5f;
                circle->model->scale = t * t + 1.0f;
            }
        }
        if (circle->time >= 0x11) {
            if (circle->time >= 0x28) {
                circle->fade = 0.0f;
            } else {
                circle->fade = njCosFn((circle->time - 0x10) * (65536.0f / 48.0f)) * 0.5f + 0.5f;
            }
        }
        if (circle->time >= 0x40) {
            Destroy(circle);
            return;
        }
        break;
    case 5:
        circle->fade -= 0.0625f;
        if (circle->fade < 0.0f) {
            circle->fade = 0.0f;
        }
        if (circle->time >= 0x80) {
            Destroy(circle);
            return;
        }
        break;
    }
    circle->angle += -65536.0f / 384.0f;
    if (circle->flare > 0.0f) {
        circle->model->angle += -65536.0f / 96.0f;
        ModelTreeScrollUv(circle->model, -5, 0);
    }
    if (circle->state != 4 && circle->state != 5) {
        if (circle->timer >= 12.0f * actor->charge + 4.0f) {
            circle->particles[circle->next].x = (syRandFn() * (1.0f / 32768.0f) - 0.5f) * 128.0f + actor->position.x;
            circle->particles[circle->next].y = 0.0f;
            circle->particles[circle->next].z = (syRandFn() * (1.0f / 32768.0f) - 0.5f) * 128.0f + actor->position.z;
            circle->next++;
            if (circle->next >= 0x20) {
                circle->next = 0;
            }
            circle->timer = 0;
        }
    }
    particle = circle->particles;
    if (circle->state == 1 || circle->state == 5) {
        for (i = 0; i < 32; i++, particle++) {
            particle->y += 2.5f;
        }
        circle->timer = circle->timer + 1.0f;
    } else {
        for (i = 0; i < 32; i++, particle++) {
            particle->y += 5.0f;
        }
        circle->timer = circle->timer + 2.0f;
    }
    circle->time++;
}

/* The glow on the ground under a unit, the sparks over it and its flare. */
void MagicCircleDraw(MagicCircle *effect, Actor *target) {
    ActorVec *point = effect->particles;
    Color color;
    Glyph glyph;
    ActorVec direction;
    s32 i;
    f32 size;

    size = (njCos(effect->counter * 682.66669f) * 0.2f + 0.8f) * effect->fade;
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
        njCnkSetEasyMultiLightColor(2, effect->flare * effect->fade * 0.5f, effect->flare * effect->fade * 0.5f,
            effect->flare * effect->fade * 0.5f);
        njCnkSetEasyMultiLightPoint(2, target->position.x + direction.x * 4096.0f,
            target->position.y + direction.y * 4096.0f, target->position.z + direction.z * 4096.0f);
        njCnkSetEasyMultiLightRange(2, 8192.0f, 8192.0f);
        njCnkSetEasyMultiLightSwitch(2, 1);
        njCnkSetEasyMultiLightColor(3, effect->flare * effect->fade * 0.5f, effect->flare * effect->fade * 0.5f,
            effect->flare * effect->fade * 0.5f);
        njCnkSetEasyMultiLightPoint(3, target->position.x - direction.x * 4096.0f,
            target->position.y - direction.y * 4096.0f, target->position.z - direction.z * 4096.0f);
        njCnkSetEasyMultiLightRange(3, 8192.0f, 8192.0f);
        njCnkSetEasyMultiLightSwitch(3, 1);
        njCnkSetEasyMultiLightMatrices();
        ((s32 (*)(void *)) * (s32 *)njCnkEasyMultiDrawObjectSlot)(effect->model);
    }
}
