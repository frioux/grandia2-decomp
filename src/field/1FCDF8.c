#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[4];
    u8 view[0x1C];
    s32 unk20;
    u8 pad24[0x2C];
    f32 distance;
    s32 angle;
} Camera;

extern s16 gFieldCamZoomMode;
extern Camera camField;
extern f32 D_00239E2C;
extern f32 CamFovDistance(s32);

/* Puts the camera at one of its three distances. */
void FieldCamSetZoomMode(s32 zoom) {
    gFieldCamZoomMode = zoom;
    switch (zoom) {
    case 0:
        camField.distance = 2400.0f;
        camField.angle = 0x1555;
        njSetCameraAngle(camField.view, 0xE38);
        break;
    case 1:
        camField.distance = 1400.0f;
        camField.angle = 0xE38;
        njSetCameraAngle(camField.view, 0x1555);
        break;
    case 2:
        camField.distance = 4500.0f;
        camField.angle = 0x16C1;
        njSetCameraAngle(camField.view, 0x888);
        break;
    }
    D_00239E2C = CamFovDistance(camField.unk20);
}
