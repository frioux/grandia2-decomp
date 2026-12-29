#include "common.h"
#include "slots.h"

typedef struct S21A170Node {
    u8 pad0[2];
    s16 index;
    f32 pos[3];
    u8 pad10[0xC];
    f32 strength;
    u8 pad20[8];
    f32 offset[3];
    u8 pad34[4];
    struct S21A170Node *next;
} S21A170Node;
typedef struct  {
    u8 pad0[0x1C];
    f32 radius;
    f32 size;
    u8 pad24[0x24];
} S21A170Body;
extern u8 *gFldPointLights;
extern s16 D_0023AF1E;
extern s16 D_0023AF20;
extern s8 D_0023AF16;
extern f32 D_0023AF34;
extern S21A170Node *D_0023AF5C;

void func_0021A170(void) {
    S21A170Node *node;
    u8 *scene;
    S21A170Body *body;
    f32 scale;
    s32 lit;
    s32 i;
    njCnkSetGaMultiLightSwitch(0, 0);
    scene = gFldPointLights;
    lit = scene[0x53] & 1;
    scale = D_0023AF34 * ((4 - D_0023AF16) * 0.25f);
    njCnkSetGaMultiLightColor(1, scale * (*((f32 *) (scene + 0x78))), scale * (*((f32 *) (scene + 0x7C))), scale * (*((f32 *) (scene + 0x7C))));
    if (D_0023AF1E != 0) {
        njCnkSetGaMultiLightSpecular(1, 1);
        njCnkSetGaMultiLightSpecularIntensity(1, D_0023AF1E * 0.333f);
        njCnkSetGaMultiLightAlpha(1, 1.0f);
        func_0025DD60(D_0023AF20);
    } else {
        njCnkSetGaMultiLightSpecular(1, 0);
    }
    if (D_0023AF5C != 0) {
        node = D_0023AF5C;
                for (i = 2; i < 5 && node != 0; i++) {
            body = ((S21A170Body *) (gFldPointLights + 8)) + node->index;
            njCnkSetGaMultiLightSwitch(i, 1);
            njCnkSetGaMultiLightPoint(i, node->pos[0], node->pos[1], node->pos[2]);
            njCnkSetGaMultiLightRange(i, body->radius, body->size);
            njCnkSetGaMultiLightColor(i, node->strength * node->offset[0], node->strength * node->offset[1], node->strength * node->offset[2]);
            if (D_0023AF1E != 0) {
                njCnkSetGaMultiLightSpecular(i, 1);
                njCnkSetGaMultiLightSpecularIntensity(i, D_0023AF1E * 0.333f);
                func_0025DD60(D_0023AF20);
            } else {
                njCnkSetGaMultiLightSpecular(i, 0);
            }
            node = node->next;
        }
    }
    njPushMatrixEx();
    njUnitMatrix(0);
    njCnkSetGaMultiLightSwitch(1, 0);
    njCnkSetGaMultiLightMatrices();
    (*((s32 (**)(void)) njPopMatrixExSlot))();
    if (lit != 0) {
        njCnkSetGaMultiLightSwitch(1, 1);
    }
}
