#include "common.h"

extern void *FldMoveCmdAlloc();
extern void FldMoveCmdGlobalAppend(void *);

s16 FldMoveCmdGlobalAdd41(s32 arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1) {
    void *temp_v0;
    void *temp_v0_2;
    temp_v0 = FldMoveCmdAlloc();
    *((s8 *) (((u8 *) temp_v0) + 2)) = 4;
    temp_v0_2 = temp_v0 + 0xC;
    *((s8 *) (((u8 *) temp_v0) + 3)) = 1;
    *((s8 *) (((u8 *) temp_v0) + 4)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 5)) = 0;
    *((s32 *) (((u8 *) temp_v0) + 0xC)) = arg0;
    *((f32 *) (((u8 *) temp_v0_2) + 8)) = fparg0;
    *((f32 *) (((u8 *) temp_v0_2) + 0xC)) = fparg1;
    *((s32 *) (((u8 *) temp_v0_2) + 4)) = arg1;
    *((s16 *) (((u8 *) temp_v0_2) + 0x10)) = arg2;
    FldMoveCmdGlobalAppend(temp_v0);
    return *((s16 *) (((u8 *) temp_v0) + 0));
}

s16 FldMoveCmdGlobalAdd42(s32 arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1) {
    void *temp_v0;
    void *temp_v0_2;
    temp_v0 = FldMoveCmdAlloc();
    *((s8 *) (((u8 *) temp_v0) + 2)) = 4;
    temp_v0_2 = temp_v0 + 0xC;
    *((s8 *) (((u8 *) temp_v0) + 3)) = 2;
    *((s8 *) (((u8 *) temp_v0) + 4)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 5)) = 0;
    *((s32 *) (((u8 *) temp_v0) + 0xC)) = arg0;
    *((f32 *) (((u8 *) temp_v0_2) + 8)) = fparg0;
    *((f32 *) (((u8 *) temp_v0_2) + 0xC)) = fparg1;
    *((s32 *) (((u8 *) temp_v0_2) + 4)) = arg1;
    *((s16 *) (((u8 *) temp_v0_2) + 0x10)) = arg2;
    FldMoveCmdGlobalAppend(temp_v0);
    return *((s16 *) (((u8 *) temp_v0) + 0));
}
