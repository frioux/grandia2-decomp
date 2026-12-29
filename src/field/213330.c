#include "common.h"
#include "slots.h"

extern s32 gCamMatrixStack;

void CamMatrixStackInit(void) {
    njInitMatrix(gCamMatrixStack, 0x80, 1);
}
