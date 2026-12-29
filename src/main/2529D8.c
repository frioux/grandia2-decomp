#include "common.h"

u32 mcCalcSaveSize(s32 arg0, s32 arg1, s32 arg2) {
    return ((u32) (arg2 + 0x25F)) >> 9;
}
