#include "common.h"

typedef struct ChrAnimBits {
    u8 pad0[7];
    u8 flags;
} ChrAnimBits;

typedef struct TenantChr {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x3B];
    s8 state;
    u8 pad46[2];
    s16 wait;
    u8 pad4A[2];
    ChrAnimBits *anim;
} TenantChr;

s32 ChrTenantOpSenseOn(void *ctl, TenantChr *c) {
    if (c->anim != 0) {
        c->anim->flags |= 1;
        c->anim->flags |= 4;
        return 0;
    }
}
