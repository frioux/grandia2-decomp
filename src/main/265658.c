#include "common.h"

extern void thEntryDrawPrimitive(s32 *, s32);
extern void thEntryDraw(s32 *, s32);
extern s32 *thOpaqueEntries;
extern s32 thOpaqueEntryCount;

void thOpaqueEntriesDraw(void) {
    s32 **var_s1;
    s32 *temp_a0;
    s32 var_s0;
    var_s1 = &thOpaqueEntries;
    var_s0 = 0;
    if (thOpaqueEntryCount > 0) {
        do {
            temp_a0 = *var_s1;
            if ((*temp_a0) & 8) {
                thEntryDrawPrimitive(temp_a0, 0);
            } else {
                thEntryDraw(temp_a0, 0);
            }
            var_s0 += 1;
            var_s1 += 0x1;
        }
        while (var_s0 < thOpaqueEntryCount);
    }
}
