#include "common.h"

extern char D_003FC428[];
extern void func_002A6A80(char *);
extern s32 D_002E7168;

void njFlipFrameBuffer(void) {
    func_002A6A80(D_003FC428);
}

void func_00259020(void) {
    D_002E7168 = 0;
}

void func_00259030(void) {
    D_002E7168 = 1;
}
