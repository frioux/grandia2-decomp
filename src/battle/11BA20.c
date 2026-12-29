#include "common.h"

extern s32 btlPartDispTable;
extern s32 btlPartDispCount;

void BtlUnitPartDispClear(s32 arg0) {
    s32 *temp_a1;
    s32 *var_v1;
    s32 var_v0;
    temp_a1 = (s32 *) ((arg0 * 4) + ((u8 *) (&btlPartDispCount)));
    if ((*temp_a1) > 0) {
        *temp_a1 = 0;
        var_v1 = (s32 *) ((arg0 << 7) + ((u8 *) (&btlPartDispTable)));
        var_v0 = 0xF;
        do {
            *var_v1 = 0;
            var_v0 -= 1;
            var_v1 += 1;
        }
        while (var_v0 >= 0);
    }
}
