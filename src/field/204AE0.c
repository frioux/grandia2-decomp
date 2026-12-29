#include "common.h"

extern void *func_00204360();
extern void func_002044B8(s32);
extern void SaveSlotsClear();
extern s32 D_002395C4;

typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
    u8 pad50[0x4];
    u32 unk54;
    s32 unk58;
} S204AE0_temp_v0;

void func_00204AE0(s32 arg0) {
    S204AE0_temp_v0 *temp_v0;
    temp_v0 = func_00204360();
    if (((u32) (temp_v0->unk54)) > 0xDFFFU) {
        temp_v0->unk4C = 0;
        temp_v0->unk54 = 0U;
        temp_v0->unk58 = 0;
        return;
    }
    func_002044B8(arg0);
    SaveSlotsClear();
    D_002395C4 = 5;
}
