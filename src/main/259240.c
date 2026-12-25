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
