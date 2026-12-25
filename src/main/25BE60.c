#include "common.h"

extern char D_003FCDF8[];
extern void func_002A6A80(char *);
extern char D_003FCE08[];
extern char D_003FCE20[];
extern char D_003FCE30[];

void njRotateLightX(void) {
    func_002A6A80(D_003FCDF8);
}

void njRotateLightXYZ(void) {
    func_002A6A80(D_003FCE08);
}

void njRotateLightY(void) {
    func_002A6A80(D_003FCE20);
}

void njRotateLightZ(void) {
    func_002A6A80(D_003FCE30);
}
