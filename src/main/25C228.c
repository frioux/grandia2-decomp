#include "ninja.h"

void njRotateY(f32 *m, s32 angle) {
    f32 s = njSin(angle);
    f32 c = njCos(angle);

    if (m == 0) {
        m = njCurrentMatrix;
    }
    njTurnRowsWholeY(m, s, c);
}

void njRotateZ(f32 *m, s32 angle) {
    f32 s = njSin(angle);
    f32 c = njCos(angle);

    if (m == 0) {
        m = njCurrentMatrix;
    }
    njTurnRowsWhole(m, 0, 4, s, c);
}
