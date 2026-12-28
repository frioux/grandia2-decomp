#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01044328(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
    BattleFree(M(s32, a0, 0x118));
}
