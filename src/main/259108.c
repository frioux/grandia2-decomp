#include "common.h"

extern char D_003FC4B0[];
extern void func_002A6A80(char *);
extern char D_003FC4C0[];
extern char D_003FC4D8[];

void njGetAction(void) {
    func_002A6A80(D_003FC4B0);
}

void njGetCameraAction(void) {
    func_002A6A80(D_003FC4C0);
}

void njGetCameraMotion(void) {
    func_002A6A80(D_003FC4D8);
}
