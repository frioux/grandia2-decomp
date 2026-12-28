#include "common.h"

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

extern S239DB8 D_00239DB8;
extern S239E28 D_00239E28;
extern S23AEE0 D_0023AEE0;
extern s32 D_0024931C;
extern s32 D_0023AF0C;
extern f32 func_00212F00(s32);
extern void func_00213360(S239DB8 *);

void func_002127D8(void) {
    (*(void (**)(f32 *))0x10070C)(D_00239DB8.eye);
    D_00239DB8.flags = 8;
    D_00239DB8.eye[2] = 2400.0f;
    D_00239DB8.unk54 = D_0024931C;
    D_00239DB8.unk5C = 1.0f;
    D_00239DB8.eye[0] = 0.0f;
    D_00239DB8.eye[1] = 0.0f;
    D_00239DB8.unk44 = 0;
    D_00239DB8.unk48 = 0;
    D_00239DB8.unk4C = 0;
    D_00239DB8.unk58 = 0;
    D_00239DB8.unk60 = 0;
    D_00239DB8.unk64 = 0;
    D_00239DB8.unk68 = 0;
    D_00239E28.state = D_0023AEE0;
    D_00239E28.state.distance = func_00212F00(D_00239DB8.angle);
    (*(void (**)(S23AEE0 *))0x100A04)(&D_00239E28.state);
    (*(void (**)(f32 *, f32, f32))0x100964)(D_00239DB8.eye, -350.0f, -60000.0f);
    func_00213360(&D_00239DB8);
    D_0023AF0C = 0;
}
