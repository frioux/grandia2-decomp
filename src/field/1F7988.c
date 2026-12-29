#include "common.h"

extern void *FldMoveCmdAlloc();
extern void FldObjMoveCmdAppendDirect(s32, void *);
extern void FldMoveCmdGlobalAppend(void *);

s16 FldObjMoveVelocityDirect(s32 arg0, void *arg1, s32 arg2, f32 fparg0) {
    void *temp_v0;

    temp_v0 = FldMoveCmdAlloc();
    *(u8 *)((u8 *)(temp_v0) + 5) = 0U;
    *(s8 *)((u8 *)(temp_v0) + 3) = 3;
    *(s8 *)((u8 *)(temp_v0) + 4) = 0;
    *(s8 *)((u8 *)(temp_v0) + 2) = 0;
    *(f32 *)((u8 *)(temp_v0) + 0xC) = (f32) *(f32 *)((u8 *)(arg1) + 0);
    *(f32 *)((u8 *)(temp_v0) + 0x10) = (f32) *(f32 *)((u8 *)(arg1) + 4);
    *(f32 *)((u8 *)(temp_v0) + 0x14) = (f32) *(f32 *)((u8 *)(arg1) + 8);
    if (arg2 & 1) {
        *(u8 *)((u8 *)(temp_v0) + 5) = 0x10U;
    }
    if (arg2 & 2) {
        *(u8 *)((u8 *)(temp_v0) + 5) = (u8) (*(u8 *)((u8 *)(temp_v0) + 5) | 0x20);
    }
    *(f32 *)((u8 *)(temp_v0) + 0x18) = fparg0;
    FldObjMoveCmdAppendDirect(arg0, temp_v0);
    return *(s16 *)((u8 *)(temp_v0) + 0);
}

s16 FldMoveCmdGlobalAdd11(s32 arg0, s32 arg1) {
    void *temp_v0;
    temp_v0 = FldMoveCmdAlloc();
    *((s32 *) (((u8 *) temp_v0) + 0xC)) = arg0;
    *((s16 *) (((u8 *) temp_v0) + 0x14)) = arg1;
    *((s8 *) (((u8 *) temp_v0) + 4)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 5)) = 0;
    *((s16 *) (((u8 *) temp_v0) + 0x16)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 2)) = 1;
    *((s8 *) (((u8 *) temp_v0) + 3)) = 1;
    FldMoveCmdGlobalAppend(temp_v0);
    return *((s16 *) (((u8 *) temp_v0) + 0));
}

s16 FldMoveCmdGlobalAdd12(s32 arg0, f32 fparg0) {
    void *temp_v0;
    temp_v0 = FldMoveCmdAlloc();
    *((f32 *) (((u8 *) temp_v0) + 0x10)) = fparg0;
    *((s16 *) (((u8 *) temp_v0) + 0x14)) = arg0;
    *((s8 *) (((u8 *) temp_v0) + 4)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 5)) = 0;
    *((s16 *) (((u8 *) temp_v0) + 0x16)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 2)) = 1;
    *((s8 *) (((u8 *) temp_v0) + 3)) = 2;
    FldMoveCmdGlobalAppend(temp_v0);
    return *((s16 *) (((u8 *) temp_v0) + 0));
}
