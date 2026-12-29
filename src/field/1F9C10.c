#include "common.h"

extern volatile s32 gFieldVSyncCount;
extern volatile s32 gFieldVSyncTotal;

void FieldVSyncHandler(void) {
    gFieldVSyncCount += 1;
    gFieldVSyncTotal += 1;
}
