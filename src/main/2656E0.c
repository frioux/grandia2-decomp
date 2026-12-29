#include "common.h"

extern void thEntryDraw(s32, s32);
extern s32 thModifierEntryCount;
extern s32 thModifierEntries;

void thModifierEntriesDraw(void) {
    s32 *var_s1;
    s32 temp_a0;
    s32 var_s0;

    var_s1 = &thModifierEntries;
    var_s0 = 0;
    if (thModifierEntryCount > 0) {
        do {
            temp_a0 = *var_s1;
            var_s0 += 1;
            var_s1 += 1;
            thEntryDraw(temp_a0, 1);
        } while (var_s0 < thModifierEntryCount);
    }
}
