#include "common.h"

extern u8 *gMembers;
extern void *gMenuTextTexList;

void func_0019FA00(u8 *id, void **out, s32 arg2, s32 arg3);

void func_001A4B88(s32 index, s32 arg1) {
    func_0019FA00(gMembers + index * 0x6C, &gMenuTextTexList, arg1, 0x100);
}
