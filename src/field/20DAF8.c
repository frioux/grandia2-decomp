#include "common.h"

extern void func_002093F8();
extern s32 func_002094E0();
extern s32 *evtAreaTable;
extern s32 D_00239ED8;
extern s32 D_248B58;

s32 func_0020DAF8(s32 arg0) {
    s32 *new_var; /* matching quirk */
    evtAreaTable = &D_248B58;
    new_var = ((u8 *) (&D_248B58)) + (-0x74A8);
    new_var = &D_248B58;
    *((s32 *) new_var) = 0;
    func_002093F8(&D_00239ED8);
    new_var = (s32 *) (((u8 *) (&D_00239ED8)) + 8);
    *((s32 *) (((u8 *) (&D_00239ED8)) + 0xC)) = 0x7D0;
    *((s32 *) (((u8 *) (&D_00239ED8)) + 0)) = 0x40;
    new_var = new_var;
    *((s32 *) (((u8 *) (&D_00239ED8)) + 4)) = 0x100;
    *new_var = 0x800;
    *((s32 *) (((u8 *) (&D_00239ED8)) + 0x10)) = 0x7D0;
    *((s32 *) (((u8 *) (&D_00239ED8)) + 0x14)) = 0x190;
    return func_002094E0(arg0, arg0 + 0x3E800);
}
