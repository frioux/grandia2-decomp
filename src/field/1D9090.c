#include "common.h"

typedef struct ChrAnimBits {
    u8 pad0[7];
    u8 flags;
} ChrAnimBits;

typedef struct TenantModel {
    u8 pad0[8];
    f32 pos[3];
} TenantModel;

typedef struct TenantChr {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    TenantModel *model;
    u8 pad10[4];
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0x21];
    s8 state;
    u8 pad46[2];
    s16 wait;
    u8 pad4A[2];
    ChrAnimBits *anim;
} TenantChr;

void ChrTenantSlotsMoveAdd41(TenantChr *, s32, s32, f32, f32);
extern s8 gChrTenantIconShown;
extern f32 gChrTenantIcon[4];

static inline s32 ClearBit(s32 flags, s32 bit) {
    return flags & ~bit;
}

s32 ChrTenantOpDisappear(void *ctl, TenantChr *c) {
    if (c->wait > 0) {
        c->wait--;
    } else if (c->state == 0x12) {
        c->flags = ClearBit(ClearBit(c->flags, 1), 0x800);
        c->state = 0;
        if (c->anim != 0) {
            c->anim->flags = ClearBit(c->anim->flags, 1);
            c->anim->flags = ClearBit(c->anim->flags, 4);
        }
        return 0;
    } else {
        c->state = 0x12;
        c->wait = 0x1E;
        ChrTenantSlotsMoveAdd41(c, 0xFFFFFF, 0x1E, 0.0f, 1.0f);
    }
    return 1;
}
