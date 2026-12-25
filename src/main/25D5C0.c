#include "common.h"

extern char D_003FD108[];
extern void func_002A6A80(char *);
extern char D_003FD118[];
extern char D_003FD128[];
extern s32 D_002E847C;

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
