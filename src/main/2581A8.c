#include "common.h"

extern char D_003FC330[];
extern void func_002A6A80(char *);
extern char D_003FC340[];
extern char D_003FC358[];

void njDistanceP2PL(void) {
    func_002A6A80(D_003FC330);
}

void njDistancePL2PL(void) {
    func_002A6A80(D_003FC340);
}

void njDrawCircle2D(void) {
    func_002A6A80(D_003FC358);
}
