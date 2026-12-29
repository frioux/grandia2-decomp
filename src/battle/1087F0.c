#include "common.h"

extern volatile s32 btlVblankCount;
extern volatile s32 btlElapsedVblanks;

void BtlVblankHandler(void) {
    btlVblankCount += 1;
    btlElapsedVblanks += 1;
}
