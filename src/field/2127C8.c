#include "common.h"
#include "field_camera.h"
#include "slots.h"

extern s32 D_00249368;

s32 func_002127C8(void) {
    return D_00249368;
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

extern S239E28 D_00239E28;
extern S23AEE0 D_0023AEE0;
extern s32 D_0024931C;
extern s32 D_0023AF0C;
extern void func_00213360(FieldCamera *);

void func_002127D8(void) {
    (*(void (**)(f32 *))njInitCameraSlot)(camField.eye);
    camField.flags = 8;
    camField.eye[2] = 2400.0f;
    camField.pitch = D_0024931C;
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
    D_00239E28.state = D_0023AEE0;
    D_00239E28.state.distance = CamFovDistance(camField.fov);
    (*(void (**)(S23AEE0 *))njSetScreenSlot)(&D_00239E28.state);
    njSetCameraDepth(camField.eye, -350.0f, -60000.0f);
    func_00213360(&camField);
    D_0023AF0C = 0;
}
