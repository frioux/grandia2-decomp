#include "common.h"

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 pad14[0x34];
    f32 unk48;
    f32 unk4C;
    f32 unk50;
} S22E870_arg0;

void ObjMoveToXYZMiniGameDraw(S22E870_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 temp_f1;
    f32 new_var; /* matching quirk */
    f32 temp_f2;
    temp_f1 = fparg0 - (arg0->unk8);
    new_var = arg0->unkC;
    temp_f2 = arg0->unk10;
    arg0->unk50 = (f32) (fparg2 - temp_f2);
    arg0->unk8 = fparg0;
    arg0->unk48 = temp_f1;
    arg0->unk4C = (f32) (fparg1 - new_var);
    arg0->unkC = fparg1;
    arg0->unk10 = fparg2;
}
