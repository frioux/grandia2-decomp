#include "common.h"

typedef struct {
    s32 unk0;
    s32 count;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Args0011BAC0;

typedef struct {
    s32 unk0;
    u8 pad4[0x1C];
    void *root;
} Unit0011BA80;

extern void ModelTreeApplyAtNode(Args0011BAC0 *, void *);

void BtlUnitPartDispSet(Unit0011BA80 *unit, s32 count, s32 value) {
    Args0011BAC0 args;

    if (count > 0) {
        args.count = count;
        args.unkC = value;
        args.unk10 = unit->unk0;
        args.unk0 = 0;
        ModelTreeApplyAtNode(&args, unit->root);
    }
}
