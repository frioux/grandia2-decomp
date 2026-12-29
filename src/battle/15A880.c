#include "common.h"

extern s32 btlEnemyUnits;

s32 AiAnyEnemyOutranks(void *arg0) {
    s32 *var_a0;
    s32 var_v1;

    var_a0 = &btlEnemyUnits;
    var_v1 = 0;
loop_1:
    var_v1 += 1;
    if (*(s32 *)((u8 *)(var_a0) + 0x128) >= *(s32 *)((u8 *)(arg0) + 0x128)) {
        return 1;
    }
    var_a0 += 149;
    if (var_v1 >= 8) {
        return 0;
    }
    goto loop_1;
}
