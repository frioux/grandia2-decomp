#include "common.h"
#include "slots.h"

extern s32 D_0016F54C;
extern s32 D_0016F554;

void BtlDropModelsRelease(void) {
    njReleaseTexture(D_0016F54C);
    njReleaseTexture(D_0016F554);
}
