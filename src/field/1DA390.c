#include "common.h"

extern void ChrTalkApproach(s32);

void ChrTalkApproachTenant(void *arg0) {
    int new_var;
    volatile long long pad;
    new_var = (*((s32 *) (((u8 *) arg0) + 0xC))) + 8;
    ChrTalkApproach(new_var);
    asm("");
}
