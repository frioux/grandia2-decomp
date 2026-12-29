#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod120After();
extern s32 BtlMod120Draw();

void BtlMod120Init(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x11c) = BattleAlloc(60);
    *(s32 *)v4 = 0;
    M(s32, a0, 0xf4) = BtlMod120After;
    M(s32, a0, 0xfc) = BtlMod120Draw;
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 8);
}
