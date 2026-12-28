#include "common.h"

void func_001F3110(s32);

s32 func_001D9670(void *ctl, void *chr, s32 id, u16 sub) {
    func_001F3110((id / 100 << 13) + (id % 100 << 8) + sub);
    return 0;
}
