#include "common.h"

extern s32 mapModelTable;

u8 func_002033F8(s32 arg0) {
    return *(u8 *)((u8 *)(((arg0 * 0x50) + mapModelTable)) + 0x3C);
}
