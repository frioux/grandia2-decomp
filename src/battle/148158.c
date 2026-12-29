#include "common.h"
#include "battle.h"

extern u8 *btlResult;
extern void *btlVictoryPropTexList;
extern u8 btlResultPortraitTexList[];
extern void BattleFree(void *block);

void BtlResultExit(void) {
    u8 *p = btlResult;

    if (p != 0) {
        if (btlVictoryPropTexList != 0) {
            mReleaseTexture(btlVictoryPropTexList);
        }
        mReleaseTexture(btlResultPortraitTexList);
        mReleaseTexture(p + 0x170);
        BattleFree(p);
        btlResult = 0;
    }
}
