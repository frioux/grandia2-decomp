#include "common.h"

extern s32 ScriptVarRead(s32, s32);
extern s16 D_0023B8D8;
extern s16 D_0023B8DA;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S22FAA0_arg0;

void LightGetPositionXYZMiniGameDraw(S22FAA0_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = arg0->unk4;
    *arg2 = arg0->unk8;
    *arg3 = arg0->unkC;
}

typedef struct {
    u8 pad0[0x3];
    u8 unk3;
} S22FAC0_arg0;

void LightOnMiniGameDraw(S22FAC0_arg0 *arg0) {
    arg0->unk3 = (u8) (arg0->unk3 | 1);
}

void LightOffMiniGameDraw(S22FAC0_arg0 *arg0) {
    arg0->unk3 = (u8) (arg0->unk3 & 0xFE);
}

void func_0022FAE0(void) {
    if (D_0023B8D8 == 0) {
        D_0023B8D8 = 1;
        D_0023B8DA = ScriptVarRead(0, 0x13) & 7;
    }
}
