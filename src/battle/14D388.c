#include "common.h"
#include "battle.h"

extern u8 *gTutorial;

void func_0014D388(void) {
    if (gTutorial != 0) {
        mReleaseTexture(gTutorial + 0x74);
    }
}
