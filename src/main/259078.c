#include "common.h"

extern void func_0025F000(s32);
extern void func_002A6A80(s32 *);
extern s32 D_003FC478;

void njFree(s32 arg0) {
    func_002A6A80(&D_003FC478);
    func_0025F000(arg0);
}
