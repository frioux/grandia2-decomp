#include "ninja.h"

void func_0025C228(f32 *m, s32 angle) {
    f32 s = func_0025D528(angle);
    f32 c = func_00257DD0(angle);

    if (m == 0) {
        m = D_002E6BA0;
    }
    njTurnRowsWholeY(m, s, c);
}

void func_0025C320(f32 *m, s32 angle) {
    f32 s = func_0025D528(angle);
    f32 c = func_00257DD0(angle);

    if (m == 0) {
        m = D_002E6BA0;
    }
    njTurnRowsWhole(m, 0, 4, s, c);
}
