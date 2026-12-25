#include "common.h"

extern void func_0019EEA0(void *);
extern void func_001A0908(u16, s32, s32, s32);

void func_0019F2A8(void *arg0) {
    *((s32 *) (((u8 *) arg0) + 8)) = 0x18;
    *((s32 *) (((u8 *) arg0) + 0xC)) = 0x18;
    func_001A0908(*(*((u16 **) (((u8 *) arg0) + 0x1C))), 0x200, *((s32 *) (((u8 *) arg0) + 0x10)), *((s32 *) (((u8 *) arg0) + 0x14)));
    *((s32 *) (((u8 *) arg0) + 0x10)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
    *((s32 *) (((u8 *) arg0) + 8)) = 0x1F8;
    *((s32 *) (((u8 *) arg0) + 0xC)) = 0x4A;
    func_0019EEA0(arg0);
}
