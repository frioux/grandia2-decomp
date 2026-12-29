#include "common.h"

extern void ChrTenantSetCount(s32);
extern s32 ChrTenantGet(s32);
extern void ChrTenantSetupRecord(s32, s32);
extern void MdlPoolSelect(s32 *);
extern s32 gFieldMapModelPool;

void ChrTenantSetupAll(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;

    var_s1 = arg0;
    ChrTenantSetCount(arg1);
    var_s0 = 0;
    MdlPoolSelect(&gFieldMapModelPool);
    if (arg1 > 0) {
        do {
            temp_v0 = ChrTenantGet(var_s0);
            var_s0 += 1;
            ChrTenantSetupRecord(temp_v0, var_s1);
            var_s1 += 0x78;
        } while (var_s0 < arg1);
    }
}
