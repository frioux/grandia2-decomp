#include "common.h"
#include "battle.h"

extern u8 *D_001708FC;
extern void *D_001661A8;
extern u8 D_00165E40[];
extern void func_0010F570(void *block);

void func_00148158(void) {
    u8 *p = D_001708FC;

    if (p != 0) {
        if (D_001661A8 != 0) {
            mReleaseTexture(D_001661A8);
        }
        mReleaseTexture(D_00165E40);
        mReleaseTexture(p + 0x170);
        func_0010F570(p);
        D_001708FC = 0;
    }
}
