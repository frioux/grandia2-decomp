#include "common.h"

s32 ChrTenantOpLoop(s32 arg0, void *arg1) {
    *((s8 *) (((u8 *) arg1) + 0x46)) = 0;
    return 1;
}
