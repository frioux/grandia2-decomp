#include "common.h"

extern void ChrMotUpdate(s32);
extern void *chrTenants;

void ChrTenantUpdateMotions(void) {
    s32 temp_a0;
    s32 temp_s4;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_v0;
    void *temp_s1;
    void *temp_v1;
    var_s0 = 0;
    temp_v1 = chrTenants;
    temp_s4 = *((s32 *) (((u8 *) temp_v1) + 4));
    if ((*((s32 *) (((u8 *) temp_v1) + 0))) > 0) {
        var_v0 = 0 * 0xBC;
        do {
            var_v0 = var_s0 * 0xBC;
            temp_s1 = var_v0 + temp_s4;
            if (!((*((u16 *) (((u8 *) temp_s1) + 8))) & 0x10)) {
                ChrMotUpdate(*((s32 *) (((u8 *) temp_s1) + 0xC)));
            } else {
                var_s0_2 = 0;
                do {
                    temp_v1 = ((u8 *) ((*((s32 *) (((u8 *) temp_s1) + 0x4C))) + (var_s0_2 * 0x10))) + 0x1C;
                    temp_a0 = *((s32 *) temp_v1);
                    var_s0_2 += 1;
                    if (temp_a0 != 0) {
                        ChrMotUpdate(temp_a0);
                    }
                }
                while (var_s0_2 < 4);
            }
            var_s0 += 1;
        }
        while (var_s0 < (*((s32 *) (((u8 *) chrTenants) + 0))));
    }
}
