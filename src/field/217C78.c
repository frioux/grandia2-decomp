#include "common.h"

void func_00217C78(void *arg0, void *arg1) {
    u8 *new_var2;
    int temp_new;
    new_var2 = (u8 *) arg1;
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) (*((f32 *) (new_var2 + 0)));
    temp_new = new_var2 + 4;
    new_var2 = (u8 *) (arg1 + 4);
  do { *((f32 *) (((u8 *) arg0) + 8)) = (f32) (*((f32 *) temp_new)); } while (0);
    *((f32 *) (((u8 *) (*(&arg0))) + 0xC)) = (f32) (*((f32 *) (new_var2 + 4)));
}
