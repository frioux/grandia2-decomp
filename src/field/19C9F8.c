#include "common.h"
#include "field_msg.h"

extern SndManager gSndManager;
extern s32 D_00246748;

void func_0019C5F8(void);

void func_0019C9F8(void) {
    gSndManager.count = 0x40;
    D_00246748 = 1;
    gSndManager.unk0 = 0;
    func_0019C5F8();
}
