#include "common.h"

extern void *ChrTenantFindById();
extern void *chrTenants;

void ChrTenantAiRestart(s32 arg0, s32 arg1) {
    s32 var_a1;
    void *var_v0;
    var_v0 = ChrTenantFindById();
    if ((var_v0 != 0) && (arg1 > 0)) {
        var_a1 = arg1;
        do {
            *((s16 *) (((u8 *) var_v0) + 4)) = 2;
            var_a1 -= 1;
            *((s8 *) (((u8 *) var_v0) + 0x46)) = 0;
            *((s16 *) (((u8 *) var_v0) + 0x48)) = 0;
            var_v0 += 0xBC;
        }
        while (var_a1 != 0);
    }
}

s32 ChrTenantGet(s32 arg0) {
    void *temp_v1;
    if ((arg0 < 0) || ((temp_v1 = chrTenants, (arg0 < (*((s32 *) (((u8 *) temp_v1) + 0)))) == 0))) {
        return 0;
    }
    return (*((s32 *) (((u8 *) temp_v1) + 4))) + (arg0 * 0xBC);
}

s32 ChrTenantGetChecked(s32 arg0) {
    void *temp_v1;
    if ((arg0 < 0) || ((temp_v1 = chrTenants, (arg0 < (*((s32 *) (((u8 *) temp_v1) + 0)))) == 0))) {
        return 0;
    }
    return (*((s32 *) (((u8 *) temp_v1) + 4))) + (arg0 * 0xBC);
}
