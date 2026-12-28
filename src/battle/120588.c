#include "common.h"
#include "battle.h"

extern s32 D_0016D6E8;

void func_00120588(void) {
    s32 i;
    SparkSlot *p = btlSparks;

    for (i = 0xF; i >= 0; i--) {
        p->data = 0;
        p++;
    }
    D_0016D6E8 = 0;
}
