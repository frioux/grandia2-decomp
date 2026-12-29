#include "common.h"

extern volatile s32 gFieldVSyncCount;

/* Waits a second of frames. */
void FieldWaitSecond(void) {
    s32 end = gFieldVSyncCount;

    end += 0x3C;
    if (gFieldVSyncCount < end) {
        do {
        } while (gFieldVSyncCount < end);
    }
}
