#include "common.h"

void LightSetDirectionTenant(void *arg0, void *arg1) {
    void **new_var;
    u8 *new_var2;
    int temp_new;
    u8 *new_var3;
    new_var2 = (u8 *) arg1;
    new_var3 = new_var2;
    *((f32 *) (((u8 *) arg0) + 0x10)) = (f32) (*((f32 *) (new_var3 + 0)));
    temp_new = new_var2 + 4;
    new_var2 = (u8 *) (arg1 + 4);
  do { *((f32 *) (((u8 *) arg0) + 0x14)) = (f32) (*((f32 *) temp_new)); } while (0);
    new_var = &arg0;
    *((f32 *) (((u8 *) (*new_var)) + 0x18)) = (f32) (*((f32 *) (new_var2 + 4)));
}
