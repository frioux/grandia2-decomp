#include "common.h"

extern char D_003FC440[];
extern void func_002A6A80(char *);

void njForwardCameraPosition(void) {
    func_002A6A80(D_003FC440);
}

f32 func_00259050(f32 x) {
    return x - (s32)x;
}
