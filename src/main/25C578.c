#include "common.h"

extern char D_003FCE60[];
extern void scePrintf(char *);
extern char D_003FCE70[];
extern void thScreenPacketUpdate(void);
extern f32 njAspectX;
extern f32 njAspectY;

void njScalor2(void) {
    scePrintf(D_003FCE60);
}

void njSec(void) {
    scePrintf(D_003FCE70);
}

void njSetAspect(f32 x, f32 y) {
    njAspectX = x;
    njAspectY = y;
    thScreenPacketUpdate();
}
