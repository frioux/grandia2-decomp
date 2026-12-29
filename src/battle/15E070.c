#include "common.h"
#include "battle.h"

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

extern Effect170910 D_00170910;
extern EffectObject *D_00170938[];
extern void *D_00161874;
extern s32 ArchiveReadAsync(s32, s32, void *);
extern void func_00123488(s32, s32, s32, f32);
extern s32 (*ModuleEntry(void *))(void *);
extern void BattleFree(void *);
extern void func_0015E500(EffectObject *, BattleUnit *);
extern void func_00121848(s32);
extern void func_0015ED00(EffectObject *, BattleUnit *);
extern void DrawViewSet(s32);

#define mSync (((void (**)(s32))0x103E64)[0])

/* Runs the screen-wide effect once it has loaded, then the units' own effects. */
void func_0015E070(void) {
    Effect170910 *effect = &D_00170910;
    BattleUnit *unit;
    s32 i;
    EffectObject **slot;

    if (D_00170910.state != 0) {
        if (D_00170910.state == 1) {
            if (ArchiveReadAsync(0, 0, 0) != 0) {
                s32 (*run)(void *);

                effect->module = D_00161874;
                func_00123488(effect->effect, 1, 0x20, 0.0f);
                mSync(0);
                mSync(0);
                mSync(2);
                run = ModuleEntry(effect->module);
                mSync(0);
                mSync(2);
                effect->run = (s32 (*)(void *))run(effect);
                D_00170910.state = 2;
            }
        } else if (D_00170910.state == 2) {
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
            func_0015E500(*slot, &D_00161B18[i]);
            if ((*slot)->unk0 == 0) {
                func_00121848((*slot)->handle);
                BattleFree(*slot);
                *slot = NULL;
            }
        }
    }
}

/* Draws the running effect and the units' own effects over the scene. */
void func_0015E210(void) {
    Effect170910 *effect = &D_00170910;
    f32 colour[4];
    s32 i;
    if (effect->draw != 0) {
        effect->draw(effect);
    }
    (*((s32 (**)(void)) 0x10066C))();
    for (i = 0; i < 12; i++) {
        if (D_00170938[i] != 0) {
            EffectObject *object;
            /* matching quirk */
            do {
            } while (0);
            object = D_00170938[i];
            if ((D_00161B18[i].flags & 1) && (D_00161B18[i].unkC > 0.0f) && (D_00161B18[i].position[1] <= 0.0f)) {
                func_0015ED00(object, &D_00161B18[i]);
            }
        }
    }
    colour[0] = colour[1] = colour[2] = colour[3] = 1.0f;
    (*((void (**)(f32 *)) 0x100980))(colour);
    (*((void (**)(s32, s32)) 0x100588))(0, 8);
    (*((void (**)(s32, s32)) 0x100588))(1, 6);
    DrawViewSet(0);
    (*((s32 (**)(void)) 0x100670))();
}
