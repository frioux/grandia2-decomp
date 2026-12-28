#include "common.h"
#include "field_msg.h"

extern SndManager D_00237238;
extern s32 D_00246748;

void func_0019C5F8(void);

void func_0019C9F8(void) {
    D_00237238.slotCount = 0x40;
    D_00246748 = 1;
    D_00237238.emitterCount = 0;
    func_0019C5F8();
}
