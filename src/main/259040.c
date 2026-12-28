#include "common.h"

extern char D_003FC440[];
extern void scePrintf(char *);

void njForwardCameraPosition(void) {
    scePrintf(D_003FC440);
}

f32 func_00259050(f32 x) {
    return x - (s32)x;
}
