#include "common.h"

extern void *FldMoveCmdAlloc();
extern void FldMoveCmdGlobalAppend(void *);

s16 FldMoveCmdGlobalAdd24(void) {
    void *temp_v0;

    temp_v0 = FldMoveCmdAlloc();
    *(s8 *)((u8 *)(temp_v0) + 4) = 0;
    *(s8 *)((u8 *)(temp_v0) + 5) = 0;
    *(s8 *)((u8 *)(temp_v0) + 2) = 2;
    *(s8 *)((u8 *)(temp_v0) + 3) = 4;
    FldMoveCmdGlobalAppend(temp_v0);
    return *(s16 *)((u8 *)(temp_v0) + 0);
}
