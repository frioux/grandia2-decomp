#include "common.h"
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
    u16 flags;
    u16 pad2;
    f32 eye[3];
    u8 pad10[0x10];
    s32 angle;
    u8 pad24[0x20];
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    u8 pad50[4];
    s32 unk54;
    s32 unk58;
    f32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    u8 pad6C[4];
} S239DB8;

typedef struct {
    s32 unk0;
    S23AEE0 state;
} S239E28;

extern S239DB8 camField;
extern S239E28 D_00239E28;
extern S23AEE0 D_0023AEE0;
extern s32 D_0024931C;
extern s32 D_0023AF0C;
extern f32 func_00212F00(s32);
extern void func_00213360(S239DB8 *);

void func_002127D8(void) {
    (*(void (**)(f32 *))njInitCameraSlot)(camField.eye);
    camField.flags = 8;
    camField.eye[2] = 2400.0f;
    camField.unk54 = D_0024931C;
    camField.unk5C = 1.0f;
    camField.eye[0] = 0.0f;
    camField.eye[1] = 0.0f;
    camField.unk44 = 0;
    camField.unk48 = 0;
    camField.unk4C = 0;
    camField.unk58 = 0;
    camField.unk60 = 0;
    camField.unk64 = 0;
    camField.unk68 = 0;
    D_00239E28.state = D_0023AEE0;
    D_00239E28.state.distance = func_00212F00(camField.angle);
    (*(void (**)(S23AEE0 *))njSetScreenSlot)(&D_00239E28.state);
    njSetCameraDepth(camField.eye, -350.0f, -60000.0f);
    func_00213360(&camField);
    D_0023AF0C = 0;
}
