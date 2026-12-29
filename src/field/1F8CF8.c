#include "common.h"
#include "slots.h"

extern void FieldGdFsLoadDirRetry(s32 *, s32);
extern void FieldGdFsChangeDirRetry(s32 *);
extern s32 gFieldDirWorkAreas;
extern s32 gFieldProgramDir;
extern s32 gFieldDataDir;
extern s32 gFieldMapDir;
extern s32 gFieldMenuDir;
extern s32 gFieldRootDirName;
extern s32 gFieldProgramDirName;
extern s32 gFieldMapDirName;
extern s32 D_00244568;
extern s32 gFieldMenuDirName;

void FieldGdFsDirsLoad(void) {
    gFieldProgramDir = gdFsCreateDirhn((*(s32 *)((u8 *)(&gFieldDirWorkAreas) + 0)), 0x10);
    gFieldMapDir = gdFsCreateDirhn((*(s32 *)((u8 *)(&gFieldDirWorkAreas) + 4)), 0x190);
    gFieldDataDir = gdFsCreateDirhn((*(s32 *)((u8 *)(&gFieldDirWorkAreas) + 8)), 0x40);
    gFieldMenuDir = gdFsCreateDirhn((*(s32 *)((u8 *)(&gFieldDirWorkAreas) + 0xC)), 0x10);
    FieldGdFsChangeDirRetry(&gFieldRootDirName);
    FieldGdFsLoadDirRetry(&gFieldProgramDirName, gFieldProgramDir);
    FieldGdFsLoadDirRetry(&gFieldMapDirName, gFieldMapDir);
    FieldGdFsLoadDirRetry(&D_00244568, gFieldDataDir);
    FieldGdFsLoadDirRetry(&gFieldMenuDirName, gFieldMenuDir);
}
