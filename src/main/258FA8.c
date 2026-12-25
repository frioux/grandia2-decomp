#include "common.h"

extern f32 D_002E7180;
extern char D_003FC418[];
extern void func_002A6A80(char *);

void func_00258FA8(f32 value) {
    D_002E7180 = value;
}

void func_00258FB8(void) {
}

void njExitSystem(void) {
    func_002A6A80(D_003FC418);
}
