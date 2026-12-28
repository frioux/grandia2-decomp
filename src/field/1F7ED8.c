#include "common.h"

extern void *func_001F6940();
extern void func_001F6AF8(void *);

s16 FldMoveCmdGlobalAdd24(void) {
    void *temp_v0;

    temp_v0 = func_001F6940();
    *(s8 *)((u8 *)(temp_v0) + 4) = 0;
    *(s8 *)((u8 *)(temp_v0) + 5) = 0;
    *(s8 *)((u8 *)(temp_v0) + 2) = 2;
    *(s8 *)((u8 *)(temp_v0) + 3) = 4;
    func_001F6AF8(temp_v0);
    return *(s16 *)((u8 *)(temp_v0) + 0);
}
