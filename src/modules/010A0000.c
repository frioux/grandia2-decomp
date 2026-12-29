#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod10ALoad();
extern s32 BtlMod10AFree();
extern s32 BtlMod10AInit();
extern s32 BtlMod10ACommand();

void BtlMod10AEntry(s32 a0) {
    M(s32, a0, 0x18) = BtlMod10ALoad;
    M(s32, a0, 0x20) = BtlMod10AFree;
    M(s32, a0, 0x1c) = BtlMod10AInit;
    M(s32, a0, 0x14) = BtlMod10ACommand;
}
