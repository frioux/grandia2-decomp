#include "common.h"

extern s32 gItemTable;

u8 ItemGetTreasureModel(s32 arg0) {
    return *(u8 *)((u8 *)(((arg0 * 0x50) + gItemTable)) + 0x3C);
}
