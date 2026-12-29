#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Layout;
extern Layout D_0023A1F0;
extern void MdlPoolSelect(Layout *);
extern s32 func_002094E0();

s32 func_0020E680(s32 base) {
    MdlPoolSelect(&D_0023A1F0);
    D_0023A1F0.unk0 = 0x46;
    D_0023A1F0.unk4 = 0x80;
    D_0023A1F0.unk8 = 0x100;
    D_0023A1F0.unkC = 0x190;
    D_0023A1F0.unk10 = 0x50;
    D_0023A1F0.unk14 = 0x64;
    return func_002094E0(base, base + 0xC000);
}
