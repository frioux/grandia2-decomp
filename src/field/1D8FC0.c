#include "common.h"

s32 ChrTenantOpSightOn(s32 arg0, void *arg1) {
    void *temp_a0;
    temp_a0 = *((void **) (((u8 *) arg1) + 0x4C));
    *((u8 *) (((u8 *) temp_a0) + 7)) = (u8) ((*((u8 *) (((u8 *) temp_a0) + 7))) | 4);
    return 0;
}
