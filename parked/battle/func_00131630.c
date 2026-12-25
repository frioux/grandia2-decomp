/* Parked: score 787. The disc keeps one more address in a saved register. */
#include "common.h"

extern u32 *D_0016F548;
extern void *D_0016F54C;
extern u32 *D_0016F550;
extern void *D_0016F554;
extern u8 *PackEntry(s32 *pack, s32 i);
extern u32 *func_0010F748(u8 **stream);
extern void func_0010F878(s32 *pack, void *data);

/* Unpacks two models and their textures from entries 7 and 8 of a pack. */
void func_00131630(s32 *pack) {
    u8 *stream;
    u32 *flags;

    stream = PackEntry(pack, 7);
    D_0016F54C = func_0010F748(&stream);
    D_0016F548 = func_0010F748(&stream);
    *D_0016F548 &= ~7;
    stream = PackEntry(pack, 8);
    D_0016F554 = func_0010F748(&stream);
    flags = func_0010F748(&stream);
    D_0016F550 = flags;
    *flags &= ~7;
    func_0010F878(pack, D_0016F54C);
    func_0010F878(pack, D_0016F554);
}
