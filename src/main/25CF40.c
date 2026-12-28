#include "common.h"

extern char D_003FCFE0[];
extern void scePrintf(char *);
extern char D_003FCFF8[];

void njSetMotionCallback(void) {
    scePrintf(D_003FCFE0);
}

void njSetNextMotionNode(void) {
    scePrintf(D_003FCFF8);
}
