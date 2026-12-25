#include "common.h"

extern char D_003FC990[];
extern void func_002A6A80(char *);
extern f32 sqrtf(f32);

void njOpenBinary(void) {
    func_002A6A80(D_003FC990);
}

f32 func_0025A910(f32 *a, f32 *b, f32 *out) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
    return sqrtf(out[0] * out[0] + out[1] * out[1] + out[2] * out[2]);
}
