#include "common.h"

void func_00217BC0(void *arg0, void *arg1) {
    u8 *new_var2;
    int temp_new;
    new_var2 = (u8 *) arg1;
    *((f32 *) (((u8 *) arg0) + 0x10)) = (f32) (*((f32 *) (new_var2 + 0)));
    temp_new = new_var2 + 4;
    new_var2 = (u8 *) (arg1 + 4);
  do { *((f32 *) (((u8 *) arg0) + 0x14)) = (f32) (*((f32 *) temp_new)); } while (0);
    *((f32 *) (((u8 *) (*(&arg0))) + 0x18)) = (f32) (*((f32 *) (new_var2 + 4)));
}
