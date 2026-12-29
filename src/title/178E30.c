#include "common.h"

extern volatile s32 gTitleVsyncCount;
extern volatile s32 gTitleVsyncTotal;

void TitleVsyncCallback(void) {
    gTitleVsyncCount += 1;
    gTitleVsyncTotal += 1;
}
