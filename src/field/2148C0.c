#include "common.h"
#pragma cc 991111-01
#include "slots.h"

typedef struct {
    s32 unk0;
    f32 distance;
    f32 width;
    f32 height;
    u8 pad10[8];
    f32 zoom;
} S239E28;
typedef struct {
    u8 pad0[0x24];
    f32 near;
    f32 far;
} S239DB8;
extern S239E28 gFieldDisplay;
extern S239DB8 camField;
extern f32 gViewScreenScaleX;
extern f32 gViewScreenScaleY;
extern f32 gViewRadiusScaleX;
extern f32 gViewSlopeX;
extern f32 gViewRadiusScaleY;
extern f32 gViewSlopeY;
extern f32 gViewFarZ;
extern f32 gViewNearZ;
#define fabsf __builtin_fabsf

void ViewFrustumUpdate(void) {
    f32 width;
    f32 height;
    f32 zoom;
    f32 angle;
    s32 unused[2];

    width = gFieldDisplay.width * 0.5f - 15.0f;
    height = gFieldDisplay.height * 0.5f - 18.0f;
    zoom = gFieldDisplay.zoom;
    gViewScreenScaleX = **(f32 **) 0x102020;
    gViewScreenScaleY = **(f32 **) 0x102024;
    width /= gViewScreenScaleX;
    height /= gViewScreenScaleY;
    width /= zoom;
    angle = (*(f32 (**)(f32)) atanfSlot)(width);
    height /= zoom;
    gViewRadiusScaleX = 1.0f / cosf(angle);
    gViewSlopeX = width;
    gViewRadiusScaleY = 1.0f / cosf((*(f32 (**)(f32)) atanfSlot)(height));
    gViewSlopeY = height;
    gViewNearZ = fabsf(camField.near);
    gViewFarZ = fabsf(camField.far);
}
