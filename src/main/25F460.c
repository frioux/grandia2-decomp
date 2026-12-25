#include "common.h"

s32 func_0025F460(u8 bcd) {
    return (bcd >> 4) * 10 + (bcd & 0xF);
}
