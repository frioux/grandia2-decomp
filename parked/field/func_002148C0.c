/* score 1332 - 4 instructions more than the disc, so the shape of the code differs */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    f32 distance;
    f32 width;
    f32 height;
    u8 pad10[8];
    f32 unk18;
} S239E28;
typedef struct  {
    u8 pad0[0x24];
    f32 near;
    f32 far;
} S239DB8;
extern S239E28 gFieldDisplay;
extern volatile S239DB8 camField;
extern f32 D_002493F8;
extern f32 D_002493FC;
extern f32 gViewRadiusScaleX;
extern f32 gViewSlopeX;
extern f32 gViewRadiusScaleY;
extern f32 gViewSlopeY;
extern f32 gViewFarZ;
extern f32 gViewNearZ;

void ViewFrustumUpdate(void) {
    f32 width;
    f32 height;
    f32 cosine;
    s32 temp_new;
    width = (gFieldDisplay.width * 0.5f) - 15.0f;
    D_002493F8 = *(*((f32 **) 0x102020));
    height = (gFieldDisplay.height * 0.5f) - 18.0f;
    width /= D_002493F8;
    D_002493FC = *(*((f32 **) 0x102024));
    height /= D_002493FC;
    temp_new = gFieldDisplay.unk18;
    width /= temp_new;
    height /= temp_new;
    cosine = (*((f32 (**)()) cosfSlot))((*((f32 (**)(f32)) atanfSlot))(width), temp_new);
    gViewSlopeX = width;
    gViewRadiusScaleX = 1.0f / cosine;
    cosine = cosf((*((f32 (**)()) atanfSlot))());
    gViewSlopeY = height;
    gViewRadiusScaleY = 1.0f / cosine;
    gViewFarZ = __builtin_fabsf(camField.far);
    gViewNearZ = __builtin_fabsf(camField.near);
}
