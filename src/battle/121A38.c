#include "common.h"

extern f32 D_00164B58;
extern f32 D_001655F8;

void func_00121A38(f32 fparg0, f32 fparg1) {
    D_00164B58 = (fparg0 * fparg1) + (D_001655F8 * (1.0f - fparg1));
}
