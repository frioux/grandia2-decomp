#include "common.h"

extern void MdlPoolSelect();
extern s32 MdlPoolLayout();
extern s32 *fldModelTable;
extern s32 gFldModelPool;
extern s32 gFldObjList;

s32 FldObjInit(s32 arg0) {
    s32 *new_var; /* matching quirk */
    fldModelTable = &gFldObjList;
    new_var = ((u8 *) (&gFldObjList)) + (-0x74A8);
    new_var = &gFldObjList;
    *((s32 *) new_var) = 0;
    MdlPoolSelect(&gFldModelPool);
    new_var = (s32 *) (((u8 *) (&gFldModelPool)) + 8);
    *((s32 *) (((u8 *) (&gFldModelPool)) + 0xC)) = 0x7D0;
    *((s32 *) (((u8 *) (&gFldModelPool)) + 0)) = 0x40;
    new_var = new_var;
    *((s32 *) (((u8 *) (&gFldModelPool)) + 4)) = 0x100;
    *new_var = 0x800;
    *((s32 *) (((u8 *) (&gFldModelPool)) + 0x10)) = 0x7D0;
    *((s32 *) (((u8 *) (&gFldModelPool)) + 0x14)) = 0x190;
    return MdlPoolLayout(arg0, arg0 + 0x3E800);
}
