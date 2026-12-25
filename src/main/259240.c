#include "common.h"

extern char D_003FC4F0[];
extern void func_002A6A80(char *);
extern char D_003FC508[];
extern char D_003FC520[];

void njGetDrawMotion(void) {
    func_002A6A80(D_003FC4F0);
}

void njGetLightAction(void) {
    func_002A6A80(D_003FC508);
}

void njGetLightMotion(void) {
    func_002A6A80(D_003FC520);
}

extern void *D_002E6BA0;
extern void func_002694B8(void *, void *);
void func_00259270(void *a) {
    func_002694B8(a, D_002E6BA0);
}
