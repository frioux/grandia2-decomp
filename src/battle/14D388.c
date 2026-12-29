#include "common.h"
#include "battle.h"

extern u8 *gTutorial;

void TutorialRelease(void) {
    if (gTutorial != 0) {
        mReleaseTexture(gTutorial + 0x74);
    }
}
