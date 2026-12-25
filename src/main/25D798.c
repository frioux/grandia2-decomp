#include "common.h"

extern char D_003FD140[];
extern void func_002A6A80(char *);
extern char D_003FD158[];

void njTranslateLight(void) {
    func_002A6A80(D_003FD140);
}

void njTranslateLightV(void) {
    func_002A6A80(D_003FD158);
}
