#include "common.h"
#include "battle.h"

extern u8 *PackEntry(s32 *pack, s32 i);
extern void *func_0010F748(u8 **stream);
extern void func_0010F878(s32 *pack, void *textures);
extern u32 *D_001703A4;
extern u32 *D_001703A8;
extern void *D_001703AC;
extern u32 *D_001703B0;
extern void *D_001703B4;
extern u32 *D_001703B8;

void func_00139190(s32 *pack) {
    u8 *stream;
    void *textures;

    stream = PackEntry(pack, 0);
    D_001703A4 = func_0010F748(&stream);
    stream = PackEntry(pack, 1);
    D_001703AC = func_0010F748(&stream);
    D_001703A8 = func_0010F748(&stream);
    *D_001703A8 &= ~7;
    stream = PackEntry(pack, 2);
    D_001703B4 = func_0010F748(&stream);
    D_001703B0 = func_0010F748(&stream);
    *D_001703B0 &= ~7;
    stream = PackEntry(pack, 11);
    D_001703B8 = func_0010F748(&stream);
    textures = D_001703AC;
    *D_001703B8 &= ~7;
    func_0010F878(pack, textures);
    func_0010F878(pack, D_001703B4);
}
