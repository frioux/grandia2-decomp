#include "common.h"

extern char D_003FCE60[];
extern void func_002A6A80(char *);
extern char D_003FCE70[];
extern void func_0026D240(void);
extern f32 D_002E6BC0;
extern f32 D_002E6BC4;

void njScalor2(void) {
    func_002A6A80(D_003FCE60);
}

void njSec(void) {
    func_002A6A80(D_003FCE70);
}

void func_0025C598(f32 x, f32 y) {
    D_002E6BC0 = x;
    D_002E6BC4 = y;
    func_0026D240();
}
