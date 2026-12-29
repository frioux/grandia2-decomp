#include "common.h"
#include "slots.h"

extern void FieldGdFsLoadDirRetry(s32 *, s32);
extern void FieldGdFsCloseRetry(s32 *);
extern s32 D_00239400;
extern s32 D_0023A348;
extern s32 D_0023A34C;
extern s32 D_0023A350;
extern s32 D_0023A354;
extern s32 D_00244550;
extern s32 D_00244558;
extern s32 D_00244560;
extern s32 D_00244568;
extern s32 D_00244570;

void func_001F8CF8(void) {
    D_0023A348 = func_00254E40((*(s32 *)((u8 *)(&D_00239400) + 0)), 0x10);
    D_0023A350 = func_00254E40((*(s32 *)((u8 *)(&D_00239400) + 4)), 0x190);
    D_0023A34C = func_00254E40((*(s32 *)((u8 *)(&D_00239400) + 8)), 0x40);
    D_0023A354 = func_00254E40((*(s32 *)((u8 *)(&D_00239400) + 0xC)), 0x10);
    FieldGdFsCloseRetry(&D_00244550);
    FieldGdFsLoadDirRetry(&D_00244558, D_0023A348);
    FieldGdFsLoadDirRetry(&D_00244560, D_0023A350);
    FieldGdFsLoadDirRetry(&D_00244568, D_0023A34C);
    FieldGdFsLoadDirRetry(&D_00244570, D_0023A354);
}
