/* The effect of a blow, one at a time for each unit: a ring of light for a
 * critical hit, a flash for a spell, sparks for the others. */
#include "common.h"
#include "slots.h"
#include "btl_env.h"
#include "btl_files.h"
#include "btl_fx.h"
#include "btl_unit.h"

extern NJS_OBJECT *fxHitRingModel;
extern BtlTexList *fxHitRingTexList;
extern NJS_OBJECT *fxHitFlashModel;
extern BtlTexList *fxHitFlashTexList;
extern SpriteFrame btlSparkBitSprite[];

#define MANY_SPARKS(type) ((type) == 2 || (type) == 5 || (type) == 7)

extern void ModelTreeScrollUv(NJS_OBJECT *node, s16 du, s16 dv);

void FxHitLoad(void *pack) {
    u8 *entry;

    entry = PackEntry(pack, 3);
    fxHitRingTexList = BtlChunkUnpackAlloc(&entry);
    fxHitRingModel = BtlChunkUnpackAlloc(&entry);
    fxHitRingModel->evalflags &= ~7;
    fxHitRingModel->child->evalflags &= ~7;
    entry = PackEntry(pack, 4);
    fxHitFlashTexList = BtlChunkUnpackAlloc(&entry);
    fxHitFlashModel = BtlChunkUnpackAlloc(&entry);
    fxHitFlashModel->evalflags &= ~7;
    BtlTexListLoadPack(pack, fxHitRingTexList);
    BtlTexListLoadPack(pack, fxHitFlashTexList);
}

void FxHitInit(void) {
    HitEffect *effect = fxHitSlots;
    s32 i;

    for (i = 0; i < BATTLE_UNITS; i++, effect++) {
        effect->type = 0;
    }
}

void FxHitRelease(void) {
    njReleaseTexture(fxHitRingTexList);
    njReleaseTexture(fxHitFlashTexList);
}

void FxHitSpawn(s32 type, s32 unit, NJS_VECTOR *p, s32 angle) {
    HitEffect *effect = &fxHitSlots[unit];

    if (effect->type != 0) {
        if (effect->light >= 0) {
            EnvLightFree(effect->light);
        }
        if (effect->sparks != NULL) {
            BattleFree(effect->sparks);
        }
    }
    effect->type = type;
    effect->light = -1;
    effect->angle = angle;
    effect->state = 0;
    effect->sparks = NULL;
    effect->roll = RANDOM() * 65535.0f;
    effect->p = *p;
}

void FxHitRingSlotUpdate(HitEffect *effect) {
    switch (effect->state) {
    case 0:
        effect->time = 0;
        effect->light = EnvLightAlloc(LIGHT_USED);
        EnvLightSetPosition(effect->light, effect->p.x, effect->p.y, effect->p.z);
        EnvLightSetColor(effect->light, 1.0f, 5.0f, 0.2f, -0.2f);
        EnvLightSetRange(effect->light, 128.0f, 256.0f);
        effect->p.x += (RANDOM() - 0.5f) * 40.0f;
        effect->p.y += (RANDOM() - 0.5f) * 40.0f;
        effect->p.z += (RANDOM() - 0.5f) * 40.0f;
        effect->state++;
    case 1:
        if (++effect->time < 42) {
            effect->level = 1.0f - effect->time * (1.0f / 42.0f);
            EnvLightSetIntensity(effect->light, effect->level);
        } else {
            EnvLightFree(effect->light);
            effect->type = 0;
        }
        break;
    }
}

void FxHitRingSlotDraw(HitEffect *effect) {
    f32 level = effect->level;
    f32 scale = 2.0f - level;
    f32 light = level / scale * 0.5f;

    njSetTexture(fxHitRingTexList);
    fxHitRingModel->pos.x = effect->p.x;
    fxHitRingModel->pos.y = effect->p.y;
    fxHitRingModel->pos.z = effect->p.z;
    fxHitRingModel->ang[1] = effect->angle;
    fxHitRingModel->child->ang[2] = effect->roll;
    fxHitRingModel->scl.x = fxHitRingModel->scl.y = fxHitRingModel->scl.z = scale;
    njCnkSetGaMultiAmbient(light, light, light);
    njCnkSetGaMultiLightNum(0);
    njCnkSetGaMultiLightMatrices();
    njCnkGaMultiDrawObject(fxHitRingModel);
}

/* Throws a burst of sparks and slows it down over 128 frames. */
void FxHitSparksSlotUpdate(HitEffect *effect) {
    HitSpark *spark;
    f32 rate;
    s32 i;

    switch (effect->state) {
    case 0:
        if (MANY_SPARKS(effect->type)) {
            effect->sparks = BattleAlloc(16 * sizeof(HitSpark));
            spark = effect->sparks;
            for (i = 16; i > 0; i--, spark++) {
                spark->v.x = (RANDOM() - 0.5f) * 6.0f;
                spark->v.y = (RANDOM() - 0.5f) * 6.0f + 8.0f;
                spark->v.z = (RANDOM() - 0.5f) * 6.0f;
                spark->size = RANDOM() + 1.0f;
                spark->angle = 0;
                spark->p.x = effect->p.x + spark->v.x * 8.0f;
                spark->p.y = effect->p.y + spark->v.y * 2.0f - 30.0f;
                spark->p.z = effect->p.z + spark->v.z * 8.0f;
                spark->spin = (RANDOM() - 0.5f) * 16384.0f;
            }
        } else {
            effect->sparks = BattleAlloc(12 * sizeof(HitSpark));
            spark = effect->sparks;
            for (i = 12; i > 0; i--, spark++) {
                spark->v.x = (RANDOM() - 0.5f) * 3.0f;
                spark->v.y = (RANDOM() - 0.5f) * 3.0f + 4.5f;
                spark->v.z = (RANDOM() - 0.5f) * 3.0f;
                spark->size = (RANDOM() + 1.0f) * 0.6f;
                spark->angle = 0;
                spark->p.x = effect->p.x + spark->v.x * 8.0f;
                spark->p.y = effect->p.y + spark->v.y * 2.0f - 30.0f;
                spark->p.z = effect->p.z + spark->v.z * 8.0f;
                spark->spin = (RANDOM() - 0.5f) * 16384.0f;
            }
        }
        effect->time = 0;
        effect->state++;
    case 1:
        rate = (128 - effect->time) * (1.0f / 128.0f);
        spark = effect->sparks;
        if (MANY_SPARKS(effect->type)) {
            for (i = 16; i > 0; i--, spark++) {
                spark->v.y -= 0.2f;
                spark->p.x += spark->v.x * rate;
                spark->p.y += spark->v.y * rate;
                spark->p.z += spark->v.z * rate;
                spark->angle += (s32)(spark->spin * rate);
            }
        } else {
            for (i = 12; i > 0; i--, spark++) {
                spark->v.y -= 0.1f;
                spark->p.x += spark->v.x * rate;
                spark->p.y += spark->v.y * rate;
                spark->p.z += spark->v.z * rate;
                spark->angle += (s32)(spark->spin * rate);
            }
        }
        if (++effect->time >= 128) {
            effect->type = 0;
            BattleFree(effect->sparks);
        }
        break;
    }
}

void FxHitSparksSlotDraw(HitEffect *effect) {
    SpriteStyle style;
    HitSpark *spark;
    s32 color;
    s32 count;

    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture(&btlFxTexList);
    njQuadTextureStart(1);
    if (effect->type < 5) {
        color = 0xFFFFA070;
    } else if (effect->type <= 6) {
        color = 0xFF70A0FF;
    } else {
        color = 0xFF70FFA0;
    }
    if (effect->time >= 64) {
        color &= 0xFFFFFF;
        color |= (s32)((128 - effect->time) * 255 * (1.0f / 64.0f)) << 24;
    }
    if (MANY_SPARKS(effect->type)) {
        njSetQuadTexture(0x17, color);
    } else {
        njSetQuadTexture(0x18, color);
    }
    style.flags = SPRITE_DEPTH;
    count = 12;
    if (effect->type == HIT_FX_SPARKS) {
        count = 16;
    }
    for (spark = effect->sparks; count > 0; count--, spark++) {
        style.scaleX = style.scaleY = spark->size;
        style.angle = spark->angle;
        BtlSpriteDraw3d(&style, btlSparkBitSprite, spark->p.x, spark->p.y, spark->p.z, 0.29411763f);
    }
    njQuadTextureEnd();
}

void FxHitFlashSlotUpdate(HitEffect *effect) {
    switch (effect->state) {
    case 0:
        effect->time = 0;
        effect->light = EnvLightAlloc(LIGHT_USED);
        EnvLightSetPosition(effect->light, effect->p.x, effect->p.y, effect->p.z);
        EnvLightSetColor(effect->light, 1.0f, 0.2f, 1.5f, 2.0f);
        EnvLightSetRange(effect->light, 128.0f, 256.0f);
        effect->state++;
    case 1:
        if (++effect->time < 52) {
            effect->level = 1.0f - effect->time / 52.0f;
            EnvLightSetIntensity(effect->light, effect->level);
        } else {
            EnvLightFree(effect->light);
            effect->type = 0;
        }
        break;
    }
}

void FxHitFlashSlotDraw(HitEffect *effect) {
    f32 level = effect->level;
    f32 scale;
    f32 light;

    if (level > 0.0f) {
        scale = 2.0f - level * level;
        light = level / scale * 0.5f;
        njSetTexture(fxHitFlashTexList);
        fxHitFlashModel->pos.x = effect->p.x;
        fxHitFlashModel->pos.y = effect->p.y;
        fxHitFlashModel->pos.z = effect->p.z;
        fxHitFlashModel->ang[1] = effect->angle;
        fxHitFlashModel->scl.x = fxHitFlashModel->scl.y = fxHitFlashModel->scl.z = scale;
        njCnkSetGaMultiAmbient(light, light, light);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(fxHitFlashModel);
    }
}

/* Runs the effects; the textures that rings and flashes share are scrolled once
 * a frame. */
void FxHitUpdate(void) {
    HitEffect *effect = fxHitSlots;
    s32 ringScrolled = 0;
    s32 flashScrolled = 0;
    s32 i;

    for (i = 0; i < BATTLE_UNITS; i++, effect++) {
        if (effect->type != 0) {
            switch (effect->type) {
            case HIT_FX_RING:
                FxHitRingSlotUpdate(effect);
                if (!ringScrolled) {
                    ModelTreeScrollUv(fxHitRingModel->child, 0, -4);
                    ringScrolled = 1;
                }
                break;
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                FxHitSparksSlotUpdate(effect);
                break;
            case HIT_FX_FLASH:
                FxHitFlashSlotUpdate(effect);
                if (!flashScrolled) {
                    ModelTreeScrollUv(fxHitFlashModel, 0, 16);
                    flashScrolled = 1;
                }
                break;
            default:
                effect->type = 0;
                break;
            }
        }
    }
}

void FxHitDraw(void) {
    HitEffect *effect = fxHitSlots;
    s32 i;

    for (i = 0; i < BATTLE_UNITS; i++, effect++) {
        if (effect->type != 0) {
            switch (effect->type) {
            case HIT_FX_RING:
                FxHitRingSlotDraw(effect);
                break;
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                FxHitSparksSlotDraw(effect);
                break;
            case HIT_FX_FLASH:
                FxHitFlashSlotDraw(effect);
                break;
            }
        }
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
