#include "common.h"

extern char D_003FC048[];
extern void func_002A6A80(char *);
extern char D_003FC068[];
extern char D_003FC080[];
extern char D_003FC098[];

void njCnkMotionTransformZXY(void) {
    func_002A6A80(D_003FC048);
}

void njCnkMotionTranslate(void) {
    func_002A6A80(D_003FC068);
}

void njCnkPreLightModel(void) {
    func_002A6A80(D_003FC080);
}

void njCnkPreLightObject(void) {
    func_002A6A80(D_003FC098);
}
