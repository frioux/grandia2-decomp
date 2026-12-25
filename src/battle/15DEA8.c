#include "common.h"
#include "battle.h"

extern u8 *PackEntry(s32 *pack, s32 i);
extern void *func_0010F748(u8 **stream);
extern void func_0010F878(s32 *pack, void *textures);
extern u32 *D_00170968;
extern void *D_0017096C;
extern u32 *D_00170970;

void func_0015DEA8(s32 *pack) {
    u8 *stream;
    void *textures;

    stream = PackEntry(pack, 5);
    D_0017096C = func_0010F748(&stream);
    D_00170968 = func_0010F748(&stream);
    *D_00170968 &= ~7;
    stream = PackEntry(pack, 6);
    D_00170970 = func_0010F748(&stream);
    textures = D_0017096C;
    *D_00170970 &= ~7;
    func_0010F878(pack, textures);
}
