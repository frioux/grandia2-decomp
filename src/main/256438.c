#include "common.h"

extern void movRequestAbort(void);
extern s32 movPlayerStatus;

void movRequestStop(void) {
    movRequestAbort();
}

s32 movIsActive(void) {
    return (u32) (movPlayerStatus - 1) < 2U;
}

s32 movIsPlaying(void) {
    return movPlayerStatus == 2;
}

s32 movGetStatus(void) {
    return movPlayerStatus;
}

extern void movPlayerGetTime(s32 *, s32 *);
void movGetTime(s32 unused, s32 *a, s32 *b) {
    movPlayerGetTime(a, b);
}

extern void movSetPause(s32);
void movPause(s32 unused, s32 a) {
    movSetPause(a);
}
