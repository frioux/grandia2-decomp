#include "common.h"

extern void dbgWidgetDraw(s32 *);
extern s32 dbgWidgets;

void dbgWidgetsRedraw(s32 arg0) {
    s32 *var_s0;
    s32 *var_s1;
    s32 temp_v0;
    s32 var_s2;
    var_s0 = &dbgWidgets;
    var_s2 = 0x7F;
    var_s1 = (s32 *) (((u8 *) (&dbgWidgets)) + 4);
    do {
        temp_v0 = *var_s1;
        var_s2 -= 1;
        var_s1 += 16;
        if ((temp_v0 != 0) && (temp_v0 == arg0)) {
            dbgWidgetDraw(var_s0);
        }
        var_s0 += 16;
    }
    while (var_s2 >= 0);
}
