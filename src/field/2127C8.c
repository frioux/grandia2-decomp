#include "common.h"
#include "field_camera.h"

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
    (*(void (**)(f32 *))0x10070C)(D_00239DB8.eye);
    D_00239DB8.flags = 8;
    D_00239DB8.eye[2] = 2400.0f;
    D_00239DB8.pitch = D_0024931C;
    D_00239DB8.zoom = 1.0f;
    D_00239DB8.eye[0] = 0.0f;
    D_00239DB8.eye[1] = 0.0f;
    D_00239DB8.lookAt[0] = 0;
    D_00239DB8.lookAt[1] = 0;
    D_00239DB8.lookAt[2] = 0;
    D_00239DB8.yaw = 0;
    D_00239DB8.unk60 = 0;
    D_00239DB8.unk64 = 0;
    D_00239DB8.unk68 = 0;
    D_00239E28.state = D_0023AEE0;
    D_00239E28.state.distance = CamFovDistance(D_00239DB8.fov);
    (*(void (**)(S23AEE0 *))0x100A04)(&D_00239E28.state);
    (*(void (**)(f32 *, f32, f32))0x100964)(D_00239DB8.eye, -350.0f, -60000.0f);
    func_00213360(&D_00239DB8);
    D_0023AF0C = 0;
}
