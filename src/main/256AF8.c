#include "common.h"

extern void movPlayerSetPosition(void);
extern void movPlayerSetSize(void);
extern void movPlayerSetDepth(f32);

void func_00256AF8(void) {
}

void movSetPosition(void) {
    movPlayerSetPosition();
}

void movSetSize(void) {
    movPlayerSetSize();
}

void movSetDepth(f32 x) {
    movPlayerSetDepth(x + 100.0f);
}
