#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod105Load();
extern s32 BtlMod105Command();

void BtlMod105Entry(s32 a0) {
    M(s32, a0, 0x18) = BtlMod105Load;
    M(s32, a0, 0x14) = BtlMod105Command;
    M(s32, a0, 0x1c) = 0;
    M(s32, a0, 0x28) = 26;
    M(s32, a0, 0x2c) = 0;
}
