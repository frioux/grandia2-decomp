/* score 695 - 1 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Layout;

extern Layout D_0023A1F0;
extern void func_002093F8(Layout *);
extern void func_002094E0(s32, s32, s32, s32);

void func_0020E680(s32 base) {
    func_002093F8(&D_0023A1F0);
    D_0023A1F0.unk0 = 0x46;
    D_0023A1F0.unk14 = 0x64;
    D_0023A1F0.unk4 = 0x80;
    D_0023A1F0.unk8 = 0x100;
    D_0023A1F0.unkC = 0x190;
    D_0023A1F0.unk10 = 0x50;
    func_002094E0(base, base + 0xC000, 0x80, 0x100);
}
