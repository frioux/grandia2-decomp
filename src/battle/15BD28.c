#include "common.h"

extern void BtlUnitSetState(void *, s32);
extern s32 AiFindAilingAlly(s32);
extern s32 AiSelectSpell(void *, s32);

s32 AiTryRevive(void *arg0) {
    s32 temp_v0;

    temp_v0 = AiFindAilingAlly(0x80);
    if ((temp_v0 != 0) && (AiSelectSpell(arg0, 0xF) != 0)) {
        *(s32 *)((u8 *)(arg0) + 0x58) = (s32) (temp_v0 & 0xF);
        BtlUnitSetState(arg0, 0xA0);
        return 1;
    }
    return 0;
}
