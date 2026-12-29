#include "common.h"

extern void MdlFileLoadTables(s32, s32, s32, s32);
extern void MdlPoolSelect(s32 *);
extern s32 gFieldTenantKeptFile;
extern s32 gFieldObjKeptFile;
extern s32 D_00239524;
extern s32 gFieldTenantKeptFileSize;
extern s32 gFieldObjKeptFileSize;
extern s32 gFldModelPool;
extern s32 gFieldMapModelPool;

void FieldMapKeptTablesLoad(s32 arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s1_2;
    if (arg0 <= 0) {
        return;
    }
    temp_s1 = gFieldTenantKeptFile;
    D_00239524 = arg0;
    if (temp_s1 != 0) {
        temp_s0 = gFieldTenantKeptFileSize;
        MdlPoolSelect(&gFieldMapModelPool);
        MdlFileLoadTables(arg0, temp_s1, temp_s0, 1);
    }
    temp_s1_2 = (temp_s1 = gFieldObjKeptFile);
    if (temp_s1_2 != 0) {
        temp_s0_2 = gFieldObjKeptFileSize;
        MdlPoolSelect(&gFldModelPool);
        MdlFileLoadTables(arg0, temp_s1_2, temp_s0_2, 0);
    }
}
