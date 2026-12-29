#include "common.h"

extern void *FldMoveCmdAlloc();
extern void FldMoveCmdGlobalAppend(void *);

s16 FldMoveCmdGlobalAdd21(s32 arg0) {
    void *temp_v0;

    temp_v0 = FldMoveCmdAlloc();
    *(s32 *)((u8 *)(temp_v0) + 0xC) = arg0;
    *(s8 *)((u8 *)(temp_v0) + 4) = 0;
    *(s8 *)((u8 *)(temp_v0) + 5) = 0;
    *(s8 *)((u8 *)(temp_v0) + 2) = 2;
    *(s8 *)((u8 *)(temp_v0) + 3) = 1;
    FldMoveCmdGlobalAppend(temp_v0);
    return *(s16 *)((u8 *)(temp_v0) + 0);
}

s16 FldMoveCmdGlobalAdd22(s32 arg0, s32 arg1) {
    void *temp_v0;
    temp_v0 = FldMoveCmdAlloc();
    *((s32 *) (((u8 *) temp_v0) + 0xC)) = arg1;
    *((s32 *) (((u8 *) temp_v0) + 0x10)) = arg0;
    *((s8 *) (((u8 *) temp_v0) + 4)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 5)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 2)) = 2;
    *((s8 *) (((u8 *) temp_v0) + 3)) = 2;
    FldMoveCmdGlobalAppend(temp_v0);
    return *((s16 *) (((u8 *) temp_v0) + 0));
}
