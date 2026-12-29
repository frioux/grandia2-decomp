#include "common.h"

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
} S22F998_arg0;

void LightSetDirectionMiniGameDraw(S22F998_arg0 *arg0, void *arg1) {
    u8 *new_var2; /* matching quirk */
    int temp_new;
    new_var2 = (u8 *) arg1;
    arg0->unk10 = (f32) (*((f32 *) (new_var2 + 0)));
    temp_new = new_var2 + 4;
    new_var2 = (u8 *) (arg1 + 4);
  do { arg0->unk14 = (f32) (*((f32 *) temp_new)); } while (0); /* matching quirk */
    *((f32 *) (((u8 *) (*(&arg0))) + 0x18)) = (f32) (*((f32 *) (new_var2 + 4)));
}
