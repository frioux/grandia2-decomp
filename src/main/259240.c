#include "common.h"

extern char D_003FC4F0[];
extern void scePrintf(char *);
extern char D_003FC508[];
extern char D_003FC520[];

void njGetDrawMotion(void) {
    scePrintf(D_003FC4F0);
}

void njGetLightAction(void) {
    scePrintf(D_003FC508);
}

void njGetLightMotion(void) {
    scePrintf(D_003FC520);
}

extern void *njCurrentMatrix;
extern void func_002694B8(void *, void *);
void njGetMatrix(void *a) {
    func_002694B8(a, njCurrentMatrix);
}
