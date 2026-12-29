#include "common.h"

extern char D_003FD108[];
extern void scePrintf(char *);
extern char D_003FD118[];
extern char D_003FD128[];
extern s32 njSuperSample;
extern f32 tanf(f32);

void njStopDisplay(void) {
    scePrintf(D_003FD108);
}

void njSubMatrix(void) {
    scePrintf(D_003FD118);
}

void njSubVector(void) {
    scePrintf(D_003FD128);
}

void njSuperSampleMode(s32 value) {
    njSuperSample = value;
}

f32 njTan(s32 x) {
    return tanf(x * 6.283184 / 65536.0);
}
