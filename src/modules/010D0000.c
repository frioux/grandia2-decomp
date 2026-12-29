#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod10DInit();
extern s32 BtlMod10DCommand();

void BtlMod10DEntry(s32 a0) {
    M(s32, a0, 0x18) = 0;
    M(s32, a0, 0x1c) = BtlMod10DInit;
    M(s32, a0, 0x14) = BtlMod10DCommand;
}
