#include "common.h"

extern char D_003FD108[];
extern void func_002A6A80(char *);
extern char D_003FD118[];
extern char D_003FD128[];
extern s32 D_002E847C;
extern f32 func_0027EC80(f32);

void njStopDisplay(void) {
    func_002A6A80(D_003FD108);
}

void njSubMatrix(void) {
    func_002A6A80(D_003FD118);
}

void njSubVector(void) {
    func_002A6A80(D_003FD128);
}

void func_0025D5F0(s32 value) {
    D_002E847C = value;
}

f32 func_0025D600(s32 x) {
    return func_0027EC80(x * 6.283184 / 65536.0);
}
