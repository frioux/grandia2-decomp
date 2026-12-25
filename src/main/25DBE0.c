#include "common.h"

extern char D_003FD1F8[];
extern void func_002A6A80(char *);
extern s32 D_002E750C;

void njYawCameraInterest(void) {
    func_002A6A80(D_003FD1F8);
}

void func_0025DBF0(s32 value) {
    D_002E750C = value;
}
