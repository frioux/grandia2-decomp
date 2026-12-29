#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

typedef struct {
    s32 state;
    u8 pad4[8];
    s32 frames;
    u8 pad10[8];
    s32 effect;
    void *module;
    s32 (*run)(void *);
    void (*draw)();
} Effect170910;

typedef struct Slot170938 {
    s32 *object;
} Slot170938;

typedef struct {
    s32 unk0;
    u8 pad4[0x14];
    s32 handle;
} EffectObject;

extern Effect170910 btlEffects;
extern EffectObject *unitEffects[];
extern void *btlReadBuffer;
extern s32 ArchiveReadAsync(s32, s32, void *);
extern void BtlLightFadeStart(s32, s32, s32, f32);
extern s32 (*ModuleEntry(void *))(void *);
extern void BattleFree(void *);
extern void UnitEffectUpdate(EffectObject *, Actor *);
extern void EnvLightFree(s32);
extern void MagicCircleDraw(EffectObject *, Actor *);
extern void DrawViewSet(s32);


/* Runs the screen-wide effect once it has loaded, then the units' own effects. */
void EffectUpdate(void) {
    Effect170910 *effect = &btlEffects;
    Actor *unit;
    s32 i;
    EffectObject **slot;

    if (btlEffects.state != 0) {
        if (btlEffects.state == 1) {
            if (ArchiveReadAsync(0, 0, 0) != 0) {
                s32 (*run)(void *);

                effect->module = btlReadBuffer;
                BtlLightFadeStart(effect->effect, 1, 0x20, 0.0f);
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
            if ((*slot)->unk0 == 0) {
                EnvLightFree((*slot)->handle);
                BattleFree(*slot);
                *slot = NULL;
            }
        }
    }
}

/* Draws the running effect and the units' own effects over the scene. */
void ScreenEffectDraw(void) {
    Effect170910 *effect = &btlEffects;
    f32 colour[4];
    s32 i;
    if (effect->draw != 0) {
        effect->draw(effect);
    }
    (*((s32 (**)(void)) njFogDisableSlot))();
    for (i = 0; i < 12; i++) {
        if (unitEffects[i] != 0) {
            EffectObject *object;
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
