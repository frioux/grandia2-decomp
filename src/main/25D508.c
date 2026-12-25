#include "common.h"

extern char D_003FD0D8[];
extern void func_002A6A80(char *);
extern s32 D_002E6C38;

void njSetWaitVsyncCount(void) {
    func_002A6A80(D_003FD0D8);
}

void func_0025D518(s32 value) {
    D_002E6C38 = value;
}
