/*
 * Reads the first controller for the field, making held buttons repeat.
 */

#include "common.h"
#include "field_pad.h"
#include "slots.h"

#define PAD_BUTTONS 32

extern FieldPad D_247390;
extern s32 gFieldPadRepeatDelay;
extern s32 gFieldPadRepeatTimers[PAD_BUTTONS];
extern s32 gFieldPadRepeatCounts[PAD_BUTTONS];

/* A button held repeats after gFieldPadRepeatDelay frames, then faster each time. */
FieldPad *FieldPadRead(void) {
    s32 delay;
    s32 i;
    s32 wait;
    FieldPad *pad = (*(FieldPad *(**)(void))pdGetPeripheralSlot)();

    D_247390 = *pad;
    delay = gFieldPadRepeatDelay;
    for (i = 0; i < PAD_BUTTONS; i++) {
        if ((D_247390.held >> i) & 1) {
            gFieldPadRepeatTimers[i]++;
            wait = delay - gFieldPadRepeatCounts[i];
            if (wait < 0) {
                wait = 0;
            }
            if (gFieldPadRepeatTimers[i] >= wait) {
                gFieldPadRepeatTimers[i] = 0;
                gFieldPadRepeatCounts[i]++;
                D_247390.pressed |= 1 << i;
            }
        } else {
            gFieldPadRepeatTimers[i] = 0;
            gFieldPadRepeatCounts[i] = 0;
        }
    }
    return &D_247390;
}
