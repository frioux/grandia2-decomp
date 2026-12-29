#include "common.h"
#include "battle.h"

extern s32 btlPoolBlocks[];
extern s32 btlPoolFirstFree;

void BattlePoolInit(void) {
    s32 i;
    s32 *p = btlPoolBlocks;

    for (i = 0x1FF; i >= 0; i--) {
        *p++ = 0;
    }
    btlPoolFirstFree = 0;
}
