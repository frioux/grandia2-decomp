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

void ChrTenantSlotsMoveAdd41(TenantChr *, s32, s32, f32, f32);

s32 ChrTenantOpAppear(void *ctl, TenantChr *c) {
    if (c->wait > 0) {
        c->wait--;
    } else if (c->state == 0x11) {
        c->flags |= 0x800;
        c->state = 0;
        if (c->anim != 0) {
            c->anim->flags |= 1;
            c->anim->flags |= 4;
        }
        return 0;
    } else {
        c->wait = 0;
        c->state = 0x11;
        ChrTenantSlotsMoveAdd41(c, 0xFFFFFF, 0x1E, 1.0f, 0.0f);
        c->flags |= 1;
    }
    return 1;
}
