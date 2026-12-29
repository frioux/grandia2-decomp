#include "common.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    s32 state;
    u8 pad4[8];
    s32 frames;
    u8 pad10[8];
    s32 effect;
    void *module;
    s32 (*run)(void *);
    u8 pad24[4];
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
extern EffectObject *D_00170938[];
extern void *btlReadBuffer;
extern s32 ArchiveReadAsync(s32, s32, void *);
extern void func_00123488(s32, s32, s32, f32);
extern s32 (*ModuleEntry(void *))(void *);
extern void BattleFree(void *);
extern void func_0015E500(EffectObject *, BattleUnit *);
extern void func_00121848(s32);


/* Runs the screen-wide effect once it has loaded, then the units' own effects. */
void func_0015E070(void) {
    Effect170910 *effect = &btlEffects;
    BattleUnit *unit;
    s32 i;
    EffectObject **slot;

    if (btlEffects.state != 0) {
        if (btlEffects.state == 1) {
            if (ArchiveReadAsync(0, 0, 0) != 0) {
                s32 (*run)(void *);

                effect->module = btlReadBuffer;
                func_00123488(effect->effect, 1, 0x20, 0.0f);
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
            func_00123488(0, 0, 0x20, 0.0f);
            BattleFree(effect->module);
        }
    }
    slot = D_00170938;
    for (i = 0; i < 12; i++, slot++) {
        if (*slot != NULL) {
            func_0015E500(*slot, &btlUnits[i]);
            if ((*slot)->unk0 == 0) {
                func_00121848((*slot)->handle);
                BattleFree(*slot);
                *slot = NULL;
            }
        }
    }
}
