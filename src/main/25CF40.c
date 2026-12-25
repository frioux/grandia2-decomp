#include "common.h"

extern char D_003FCFE0[];
extern void func_002A6A80(char *);
extern char D_003FCFF8[];

void njSetMotionCallback(void) {
    func_002A6A80(D_003FCFE0);
}

void njSetNextMotionNode(void) {
    func_002A6A80(D_003FCFF8);
}
