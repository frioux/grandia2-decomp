#include "common.h"

extern char D_003FC310[];
extern void func_002A6A80(char *);
extern char D_003FC320[];

void njDistanceL2L(void) {
    func_002A6A80(D_003FC310);
}

void njDistanceL2PL(void) {
    func_002A6A80(D_003FC320);
}
