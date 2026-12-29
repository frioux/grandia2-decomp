/*
 * Reads the controllers once a frame.
 */

#include "common.h"
#include "slots.h"

typedef struct  {
    u32 data[13];
} S247390;

extern S247390 gFieldPadState;
extern s32 gFieldPadRepeatDelay;
extern s32 gFieldPadRepeatTimers[32];
extern s32 gFieldPadRepeatCounts[32];

S247390 *FieldPadRead(void) {
    s32 now;
    s32 i;
    s32 held;
    S247390 *src = (*((S247390 *(**)(void)) pdGetPeripheralSlot))();
    gFieldPadState = *src;
    now = gFieldPadRepeatDelay;
    for (i = 0; i < 32; i++) {
        if ((gFieldPadState.data[2] >> i) & 1) {
            gFieldPadRepeatTimers[i]++;
            held = now - gFieldPadRepeatCounts[i];
            if (held < 0) {
                held = 0;
            }
            if (gFieldPadRepeatTimers[i] >= held) {
                gFieldPadRepeatTimers[i] = 0;
                gFieldPadRepeatCounts[i]++;
                gFieldPadState.data[4] |= 1 << i;
            }
        } else {
            gFieldPadRepeatTimers[i] = 0;
            gFieldPadRepeatCounts[i] = 0;
        }
    }
    return &gFieldPadState;
}
