#include "common.h"

extern char D_003FD1A0[];
extern void scePrintf(char *);
extern char D_003FD1B8[];

void njUnitRotPortion(void) {
    scePrintf(D_003FD1A0);
}

void njUnitTransPortion(void) {
    scePrintf(D_003FD1B8);
}

typedef struct {
    f32 x, y, z;
} Vec;
extern f32 njSqrt(f32);

f32 njUnitVector(Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 length = njSqrt(x * x + y * y + z * z);
    f32 scale = 1.0f / length;

    v->x = x * scale;
    v->y = y * scale;
    v->z = z * scale;
    return length;
}
