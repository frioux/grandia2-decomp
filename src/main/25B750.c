#include "common.h"

extern char D_003FCD80[];
extern void func_002A6A80(char *);
extern char D_003FCD90[];
extern char D_003FCDA8[];

void njRenderStart(void) {
    func_002A6A80(D_003FCD80);
}

void njRenderTextureNum(void) {
    func_002A6A80(D_003FCD90);
}

void func_0025B770(void) {
}

void njResMatrix(void) {
    func_002A6A80(D_003FCDA8);
}
