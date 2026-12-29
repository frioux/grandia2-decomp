#include "common.h"

void OccsWakeById(s32);

s32 ChrTenantOpStartOccs(void *ctl, void *chr, s32 id, u16 sub) {
    OccsWakeById((id / 100 << 13) + (id % 100 << 8) + sub);
    return 0;
}
