#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} S22F1C0_arg0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S22F1C0_arg1;

void func_0022F1C0(S22F1C0_arg0 *arg0, S22F1C0_arg1 *arg1) {
    arg0->unk18 = (s32) arg1->unk0;
    arg0->unk1C = (s32) arg1->unk4;
    arg0->unk20 = (s32) arg1->unk8;
}

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} S22F1E0_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S22F1E0_arg1;

void func_0022F1E0(S22F1E0_arg0 *arg0, S22F1E0_arg1 *arg1) {
    arg0->unk24 = (f32) arg1->unk0;
    arg0->unk28 = (f32) arg1->unk4;
    arg0->unk2C = (f32) arg1->unk8;
}

void func_0022F200(S22F1E0_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk24 = fparg0;
    arg0->unk28 = fparg1;
    arg0->unk2C = fparg2;
}
