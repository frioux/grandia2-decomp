#include "common.h"
#include "battle.h"

extern u8 D_0016CBE8[];
extern s32 D_0016CBD0;
extern s32 D_0016CBD4;
extern void func_0010F570(s32);

void func_001159A8(void) {
    mReleaseTexture(D_0016CBE8);
    D_0016CBD0 = 0;
    func_0010F570(D_0016CBD4);
}
