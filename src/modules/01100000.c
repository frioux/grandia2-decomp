#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod110Init();
extern s32 BtlMod110Command();

void BtlMod110Entry(s32 a0) {
    M(s32, a0, 0x18) = 0;
    M(s32, a0, 0x14) = BtlMod110Command;
    M(s32, a0, 0x1c) = BtlMod110Init;
}
