#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} S218E68Vec;

typedef struct {
    u8 pad0[3];
    u8 flags;
    u8 pad4[0xC];
    f32 position[3];
    u8 pad1C[0xC];
    f32 scale[3];
} S218E68Source;

extern u8 *D_00249458;
extern u8 *gFldPointLights;
extern f32 D_00249460[3];
extern f32 D_00249470[3];
extern f32 D_0023AF34;
extern f32 D_0023AF38;
extern f32 D_0023AF40;
extern f32 D_0023AF44;
extern f32 D_0023AF48;
extern void MtxTransformFull(S218E68Vec *, S218E68Vec *);

void func_00218E68(void) {
    S218E68Vec v;
    S218E68Source *src;
    f32 x;
    f32 y;
    f32 z;
    f32 *camera;

    src = (S218E68Source *)(gFldPointLights + 0x50);
    v.x = src->position[0];
    v.y = src->position[1];
    v.z = src->position[2];
    v.w = 0.0f;
    MtxTransformFull(&v, &v);
    y = v.y;
    z = v.z;
    njCnkSetEasyLight(v.x, y, z);
    njCnkSetEasyLightIntensity(D_0023AF34, D_0023AF38);
    njCnkSetEasyLightColor(D_0023AF40, D_0023AF44, D_0023AF48);
    x = D_0023AF40 * D_0023AF38;
    y = D_0023AF44 * D_0023AF38;
    z = D_0023AF48 * D_0023AF38;
    njCnkSetEasyMultiAmbient(x, y, z);
    njCnkSetSimpleMultiAmbient(x, y, z);
    njCnkSetGaMultiAmbient(x, y, z);
    camera = (f32 *)(D_00249458 + 0x40);
    njCnkSetEasyMultiLightVector(camera[1], camera[2], camera[3]);
    njCnkSetEasyMultiLightColor(1, src->scale[0] * D_0023AF34, src->scale[1] * D_0023AF34,
                                               src->scale[2] * D_0023AF34);
    (*(void (**)(f32, f32, f32))njCnkSetGaMultiLightVectorSlot)(src->position[0], src->position[1], src->position[2]);
    njCnkSetGaMultiLightColor(1, src->scale[0] * D_0023AF34, src->scale[1] * D_0023AF34,
                                               src->scale[2] * D_0023AF34);
    src = (S218E68Source *)(gFldPointLights + 0x98);
    if (src->flags & 1) {
        njCnkSetGaMultiExtraColorSwitch(1);
    } else {
        njCnkSetGaMultiExtraColorSwitch(0);
    }
    njCnkSetGaMultiExtraColor(src->scale[0], src->scale[1], src->scale[2]);
    njCnkSetEasyMultiLightMatrices();
    njCnkSetSimpleMultiLightMatrices();
    func_0025E018(D_00249470[0], D_00249470[1], D_00249470[2]);
    func_0025E030(D_00249460[0], D_00249460[1], D_00249460[2]);
    njCnkSetGaMultiLightMatrices();
}
