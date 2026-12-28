#include "common.h"

extern char D_003FD0F8[];
extern void scePrintf(char *);
extern f32 sqrtf(f32);

void njSpecularMode(void) {
    scePrintf(D_003FD0F8);
}

f32 func_0025D588(f32 x) {
    return sqrtf(x);
}
