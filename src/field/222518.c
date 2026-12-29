#include "common.h"

extern s32 D_0023B270;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
} S222518_new_var2;

void func_00222518(s32 *arg0, f32 *arg1) {
    S222518_new_var2 *new_var2; /* matching quirk */
    s32 *new_var4; /* matching quirk */
    u8 *new_var5; /* matching quirk */
    s32 *new_var; /* matching quirk */
  do { new_var = (new_var2 = &D_0023B270); } while (0); /* matching quirk */
    *arg1 = new_var2->unk4;
    *arg0 = *(new_var4 = (s32 *) (new_var5 = ((u8 *) new_var) + 0xC));
}
