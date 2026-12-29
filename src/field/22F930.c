#include "common.h"

typedef struct {
    u8 pad0[0x32];
    u16 unk32;
} S22F930_arg0;

void ChrObjSetFlagsMiniGameDraw(S22F930_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        arg0->unk32 = (u16) ((arg0->unk32) | arg1);
        return;
    }
    arg0->unk32 = (u16) ((arg0->unk32) & (~arg1));
}

typedef struct {
    u8 pad0[0x38];
    u16 unk38;
} S22F958_arg0;

void ChrObjSetFlags2MiniGameDraw(S22F958_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        arg0->unk38 = (u16) ((arg0->unk38) | arg1);
        return;
    }
    arg0->unk38 = (u16) ((arg0->unk38) & (~arg1));
}

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
} S22F980_arg0;

void LightSetColorMiniGameDraw(S22F980_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk28 = fparg0;
    arg0->unk2C = fparg1;
    arg0->unk30 = fparg2;
}
