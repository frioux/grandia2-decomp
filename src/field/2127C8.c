#include "common.h"
#include "field_camera.h"
#include "slots.h"

extern s32 gCamLockFlags;

s32 CamLockGet(void) {
    return gCamLockFlags;
}

typedef struct {
    f32 distance;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} S23AEE0;

typedef struct {
    s32 unk0;
    S23AEE0 state;
} S239E28;

extern S239E28 gFieldDisplay;
extern S23AEE0 gCamDefaultScreen;
extern s32 gCamPitchLow;
extern s32 gCamEntryYawOffset;
extern void CamApply(FieldCamera *);

void CamFieldInit(void) {
    (*(void (**)(f32 *))njInitCameraSlot)(camField.eye);
    camField.flags = 8;
    camField.eye[2] = 2400.0f;
    camField.pitch = gCamPitchLow;
    camField.zoom = 1.0f;
    camField.eye[0] = 0.0f;
    camField.eye[1] = 0.0f;
    camField.lookAt[0] = 0;
    camField.lookAt[1] = 0;
    camField.lookAt[2] = 0;
    camField.yaw = 0;
    camField.unk60 = 0;
    camField.unk64 = 0;
    camField.unk68 = 0;
    gFieldDisplay.state = gCamDefaultScreen;
    gFieldDisplay.state.distance = CamFovDistance(camField.fov);
    (*(void (**)(S23AEE0 *))njSetScreenSlot)(&gFieldDisplay.state);
    njSetCameraDepth(camField.eye, -350.0f, -60000.0f);
    CamApply(&camField);
    gCamEntryYawOffset = 0;
}
