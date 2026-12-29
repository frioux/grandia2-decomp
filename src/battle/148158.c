#include "common.h"
#include "battle.h"

extern u8 *btlResult;
extern void *D_001661A8;
extern u8 D_00165E40[];
extern void BattleFree(void *block);

void BtlResultExit(void) {
    u8 *p = btlResult;

    if (p != 0) {
        if (D_001661A8 != 0) {
            mReleaseTexture(D_001661A8);
        }
        mReleaseTexture(D_00165E40);
        mReleaseTexture(p + 0x170);
        BattleFree(p);
        btlResult = 0;
    }
}
