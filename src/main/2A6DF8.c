#include "common.h"

extern s32 RemoveDmacHandler(s32, s32);
extern s32 func_002A55B8(s32);
extern s32 D_003FA73C;
extern s32 D_01149E94;

void func_002A6DF8(void) {
    func_002A55B8(5);
    RemoveDmacHandler(5, D_01149E94);
    D_003FA73C = 0;
}
