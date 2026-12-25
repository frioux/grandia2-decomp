#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 unk14[0x38];
    s32 unk4C;
    s32 unk50;
    u8 unk54[8];
} Entry;

extern Entry *D_00187B28;

void func_0017A218(s32 i) {
    Entry *entry = &D_00187B28[i];

    entry->unk8 = 0;
    entry->unkC = 0;
    entry->unk10 = 0;
    entry->unk0 = 0;
    entry->unk2 = 0;
    entry->unk50 = 0;
    (*(void (**)(void *, s32, s32))0x10199C)(entry->unk14, 0, 0x38);
}
