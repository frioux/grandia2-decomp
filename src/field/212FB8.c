#include "common.h"

f32 PadPressureRatio(u32 arg0) {
    f32 var_f1;
    int new_var;
    if (arg0 >= 0) {
  do { var_f1 = (f32) arg0; } while (0);
    } else {
        var_f1 = 2.0f * ((f32) ((arg0 & (new_var = 1)) | (((u32) arg0) >> 1)));
    }
    return var_f1 / 255.0f;
}
