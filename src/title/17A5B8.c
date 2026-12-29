#include "common.h"

extern s32 gCardPorts;

s32 CardProgressCallback(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_v1;
    temp_v1 = gCardPorts + (arg0 * 0x5C);
    *((s32 *) (((u8 *) temp_v1) + 8)) = arg2;
    *((s32 *) (((u8 *) temp_v1) + 0xC)) = arg3;
    *((s32 *) (((u8 *) temp_v1) + 0x10)) = arg1;
    return 0;
}
