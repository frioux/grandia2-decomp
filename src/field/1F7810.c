#include "common.h"

extern void *FldMoveCmdAlloc();
extern void FldObjMoveCmdAppend(s32, void *);
extern void FldObjMoveCmdAppendDirect(s32, void *);

s16 FldObjMoveVelocity(s32 arg0, void *arg1, s32 arg2, f32 fparg0) {
    void *temp_v0;

    temp_v0 = FldMoveCmdAlloc();
    *(s8 *)((u8 *)(temp_v0) + 4) = 0;
    *(s8 *)((u8 *)(temp_v0) + 3) = 3;
    *(u8 *)((u8 *)(temp_v0) + 5) = 0U;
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
    FldObjMoveCmdAppend(arg0, temp_v0);
    return *(s16 *)((u8 *)(temp_v0) + 0);
}

s16 FldObjMoveToDirect(s32 arg0, void *arg1, s32 arg2, f32 fparg0) {
    void *temp_v0;
    temp_v0 = FldMoveCmdAlloc();
    *((u8 *) (((u8 *) temp_v0) + 5)) = 0U;
    *((s8 *) (((u8 *) temp_v0) + 3)) = 2;
    *((s8 *) (((u8 *) temp_v0) + 4)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 2)) = 0;
    *((f32 *) (((u8 *) temp_v0) + 0xC)) = (f32) (*((f32 *) (((u8 *) arg1) + 0)));
    *((f32 *) (((u8 *) temp_v0) + 0x10)) = (f32) (*((f32 *) (((u8 *) arg1) + 4)));
    *((f32 *) (((u8 *) temp_v0) + 0x14)) = (f32) (*((f32 *) (((u8 *) arg1) + 8)));
    *((f32 *) (((u8 *) temp_v0) + 0x18)) = fparg0;
    if (arg2 & 1) {
        *((u8 *) (((u8 *) temp_v0) + 5)) = 0x10U;
    }
    if (arg2 & 2) {
        *((u8 *) (((u8 *) temp_v0) + 5)) = (u8) ((*((u8 *) (((u8 *) temp_v0) + 5))) | 0x20);
    }
    FldObjMoveCmdAppendDirect(arg0, temp_v0);
    return *((s16 *) (((u8 *) temp_v0) + 0));
}
