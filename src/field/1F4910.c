#include "common.h"

void func_001F4910(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 *new_var;
    f32 temp_f1;
    f32 temp_f2;
    f32 *new_var2;
    temp_f1 = fparg0 - (*((f32 *) (((u8 *) arg0) + 8)));
    new_var = (f32 *) (((u8 *) arg0) + 0x50);
    *((f32 *) (((u8 *) arg0) + 0x4C)) = (f32) (fparg1 - (*((f32 *) (((u8 *) arg0) + 0xC))));
    temp_f2 = *((f32 *) (((u8 *) arg0) + 0x10));
    *new_var = (f32) (fparg2 - temp_f2);
    *((f32 *) (((u8 *) arg0) + 8)) = fparg0;
    new_var2 = (f32 *) (((u8 *) arg0) + 0x48);
    *new_var2 = temp_f1;
    *((f32 *) (((u8 *) arg0) + 0xC)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x10)) = fparg2;
}
