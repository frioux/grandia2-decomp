#include "common.h"

extern f32 func_0015F768(f32 *, f32 *);
extern f32 func_0015F878(f32);

/* Makes a vector one long. */
void func_0010D310(f32 *v) {
    f32 scale = func_0015F878(func_0015F768(v, v));

    *v++ *= scale;
    *v++ *= scale;
    *v *= scale;
}
