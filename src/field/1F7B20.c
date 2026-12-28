#include "common.h"

extern void *func_001F6940();
extern void func_001F6AF8(void *);

s16 func_001F7B20(s32 arg0) {
    void *temp_v0;

    temp_v0 = func_001F6940();
    *(s32 *)((u8 *)(temp_v0) + 0xC) = arg0;
    *(s8 *)((u8 *)(temp_v0) + 4) = 0;
    *(s8 *)((u8 *)(temp_v0) + 5) = 0;
    *(s8 *)((u8 *)(temp_v0) + 2) = 2;
    *(s8 *)((u8 *)(temp_v0) + 3) = 1;
    func_001F6AF8(temp_v0);
    return *(s16 *)((u8 *)(temp_v0) + 0);
}

s16 FldMoveCmdGlobalAdd22(s32 arg0, s32 arg1) {
    void *temp_v0;
    temp_v0 = func_001F6940();
    *((s32 *) (((u8 *) temp_v0) + 0xC)) = arg1;
    *((s32 *) (((u8 *) temp_v0) + 0x10)) = arg0;
    *((s8 *) (((u8 *) temp_v0) + 4)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 5)) = 0;
    *((s8 *) (((u8 *) temp_v0) + 2)) = 2;
    *((s8 *) (((u8 *) temp_v0) + 3)) = 2;
    func_001F6AF8(temp_v0);
    return *((s16 *) (((u8 *) temp_v0) + 0));
}
