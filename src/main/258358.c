#include "common.h"

extern void thPolygon3DEntry(s32, s32);

void njDrawPolygon3DExSetData(s32 a, s32 b) {
    thPolygon3DEntry(b, a);
}
