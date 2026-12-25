#include "common.h"

extern char D_003FC538[];
extern void func_002A6A80(char *);
extern char D_003FC550[];
extern char D_003FC568[];
extern char D_003FC580[];
extern char D_003FC598[];
extern char D_003FC5B0[];

void njGetMotionRotate(void) {
    func_002A6A80(D_003FC538);
}

void njGetMotionScale(void) {
    func_002A6A80(D_003FC550);
}

void njGetMotionTranslate(void) {
    func_002A6A80(D_003FC568);
}

void njGetPaletteData(void) {
    func_002A6A80(D_003FC580);
}

void njGetPaletteMode(void) {
    func_002A6A80(D_003FC598);
}

void njGetPeripheral(void) {
    func_002A6A80(D_003FC5B0);
}
