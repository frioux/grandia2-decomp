#include "common.h"

extern s32 *fldModelTable;

void FldObjClearAllMoves(void) {
    s32 temp_a1;
    s32 var_a0;
    u8 *new_var; /* matching quirk */
    void *temp_v0;
    temp_a1 = *fldModelTable;
    var_a0 = 0;
    if (temp_a1 > 0) {
        do {
            new_var = ((u8 *) (&fldModelTable[var_a0])) + 4;
            temp_v0 = *((void **) new_var);
            var_a0 += 1;
            if (temp_v0 != 0) {
                *((s32 *) (((u8 *) temp_v0) + 0x48)) = 0;
                *((s32 *) (((u8 *) temp_v0) + 0x4C)) = 0;
                *((s32 *) (((u8 *) temp_v0) + 0x50)) = 0;
            }
        }
        while (var_a0 < temp_a1);
    }
}
