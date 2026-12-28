#include "common.h"

void func_001F59D0(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) & (~arg1));
}

void func_001F59F8(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x38)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x38))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x38)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x38))) & (~arg1));
}

#include "field_movecmd.h"

extern FldMoveCmdPool *func_00208AE0(s32);
extern FldMoveCmdPool *D_002471C0;
extern FldMoveCmd *D_002471C8;

/* Allocates the pool of move commands and empties the global list. */
void FldMoveCmdPoolInit(void) {
    FldMoveCmdPool *pool;
    s32 i;

    D_002471C0 = pool = func_00208AE0(0x2C04);
    D_002471C0->count = 0x100;
    for (i = 0; i < D_002471C0->count; i++) {
        D_002471C0->slots[i].used = 0;
    }
    D_002471C8 = NULL;
}
