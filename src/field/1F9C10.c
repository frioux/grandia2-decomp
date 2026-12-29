#include "common.h"

extern volatile s32 gFieldVSyncCount;
extern volatile s32 D_00239814;

void FieldVSyncHandler(void) {
    gFieldVSyncCount += 1;
    D_00239814 += 1;
}
