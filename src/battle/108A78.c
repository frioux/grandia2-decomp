#include "common.h"
#include "slots.h"

extern void func_00108998();
extern s32 D_001657B8;
extern s32 D_001657C8;

void func_00108A78(void) {
    njCalcTexture(1);
    func_00108998(&D_001657B8, &D_001657C8, 0x200, 0x200, 0);
}
