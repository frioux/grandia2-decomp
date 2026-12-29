#include "common.h"
#include "slots.h"

extern s32 btlPoolBlocks;

void BattlePoolFreeAll(void) {
    s32 *var_s0;
    s32 temp_v0;
    s32 var_s1;

    var_s1 = 0x1FF;
    var_s0 = &btlPoolBlocks;
    do {
        temp_v0 = *var_s0;
        var_s1 -= 1;
        var_s0 += 1;
        if (temp_v0 != 0) {
            (*(s32 (**)(s32))memFreeSlot)(temp_v0);
        }
    } while (var_s1 >= 0);
}
