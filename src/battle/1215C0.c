#include "common.h"
#include "slots.h"

typedef struct  {
    f32 unk0[5];
    f32 fog[3];
    u8 pad20[0x10];
    f32 unk30[3];
} View001215C0;
typedef struct  {
    s32 unk0;
    u8 pad4[0x28];
} Lamp001215C0;
typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 colour[4];
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 place[3];
    f32 direction[3];
    Lamp001215C0 lamp[16];
} Light001215C0;
typedef struct  {
    s32 flags;
    f32 now;
    f32 step;
} Dim001215C0;
extern const View001215C0 envStageParam;
extern Light001215C0 btlLight;
extern f32 envShadowLightDir[];
extern f32 envShadowMatrix[];
extern Dim001215C0 btlLightFade;
extern s32 btlLightSlotCount;

/* Sets the battle's light up from the stage's, and the matrix that flattens
 * things into their shadows on the ground. */
void func_001215C0(void) {
    const View001215C0 *view = &envStageParam;
    Light001215C0 *light = &btlLight;
    Lamp001215C0 *lamp;
    s32 i;
    light->unk4 = 0.0f;
    light->unk0 = 1.0f;
    light->unkC = 1.0f;
    light->unk24 = 1.0f;
    light->unk28 = 1.0f;
    light->unk8 = view->unk0[4];
    light->colour[0] = view->unk0[0];
    light->colour[1] = view->unk0[1];
    light->colour[2] = view->unk0[2];
    light->colour[3] = view->unk0[3];
    light->unk20 = 0.5f;
    light->unk2C = 1.0f;
    light->place[0] = view->unk30[0];
    light->place[1] = view->unk30[1];
    light->place[2] = view->unk30[2];
    light->direction[0] = envShadowLightDir[0] = view->fog[0];
    light->direction[1] = envShadowLightDir[1] = view->fog[1];
    light->direction[2] = envShadowLightDir[2] = view->fog[2];
    ((void (*)(f32 *)) *(s32 *)njUnitVectorSlot)(light->direction);
    for (i = 0, lamp = light->lamp; i < 16; i++) {
        lamp->unk0 = 0;
        lamp++;
    }
    btlLightFade.now = 1.0f;
    btlLightFade.step = 0.0f;
    btlLightSlotCount = 0;
    envShadowMatrix[0] = 1.0f;
    envShadowMatrix[4] = -btlLight.direction[0] / btlLight.direction[1];
    envShadowMatrix[8] = 0.0f;
    envShadowMatrix[12] = 0.01f;
    envShadowMatrix[1] = 0.0f;
    envShadowMatrix[5] = 0.0f;
    envShadowMatrix[9] = 0.0f;
    envShadowMatrix[13] = 0.01f;
    envShadowMatrix[2] = 0.0f;
    envShadowMatrix[6] = -btlLight.direction[2] / btlLight.direction[1];
    envShadowMatrix[10] = 1.0f;
    envShadowMatrix[14] = 0.01f;
    envShadowMatrix[3] = 0.0f;
    envShadowMatrix[7] = 0.0f;
    envShadowMatrix[11] = 0.0f;
    envShadowMatrix[15] = 1.0f;
    ((void (*)(void)) *(s32 *)func_0025DC70Slot)();
    ((void (*)(s32)) *(s32 *)func_0025DD50Slot)(1);
    ((void (*)(f32)) *(s32 *)LightSetCalcThresholdSlot)(10000.0f);
}
