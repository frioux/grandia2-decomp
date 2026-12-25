#include "common.h"

extern s32 func_00278470();
extern s32 func_00288360(s32);

s32 func_00278598(s32 arg0) {
    unsigned long long new_var2;
    short new_var;
    s32 var_v0;
    var_v0 = 0;
    new_var2 = func_00278470();
    if (new_var2 == 0) {
        new_var = 0;
        var_v0 = func_00288360(arg0) != new_var;
    }
    return var_v0;
}
