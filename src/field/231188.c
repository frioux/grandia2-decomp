#include "common.h"

extern void func_00231650(s32 *);
extern void DbgDrawTwoDigits(s32, s32, s16, s32);
extern s16 D_0023B8DA;
extern s32 D_0023B8E0;
extern s32 D_0023B9B0;
extern s16 D_00249898[];
extern s16 D_0024989C[];

void func_00231188(void) {
}

void func_00231190(void) {
    func_00231650(&D_0023B9B0);
    DbgDrawTwoDigits(0x34, 0x4C, D_00249898[0], 0);
    func_00231650((s32 *) (((u8 *) (&D_0023B9B0)) + 0x28));
    DbgDrawTwoDigits(0x1D6, 0x17A, D_0024989C[0], 1);
    func_00231650((s32 *) (((u8 *) (&D_0023B9B0)) + 0xA0));
    DbgDrawTwoDigits(0x224, 0x19A, *((s32 *) ((D_0023B8DA * 2) + ((u8 *) (&D_0023B8E0)))), 2);
}
