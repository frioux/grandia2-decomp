#include "common.h"

typedef struct ChrAnimBits {
    u8 pad0[7];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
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

s32 ChrTenantOpShowIcon(void *ctl, TenantChr *c, s32 radius, s32 time) {
    if (c->wait > 0) {
        c->wait--;
    } else if (c->state == 0x14) {
        c->state = 0;
        gChrTenantIconShown = 0;
        return 0;
    } else {
        c->state = 0x14;
        c->wait = time;
        gChrTenantIconShown = 1;
        gChrTenantIcon[0] = c->model->pos[0];
        gChrTenantIcon[1] = c->model->pos[1];
        gChrTenantIcon[2] = c->model->pos[2];
        gChrTenantIcon[3] = radius;
        c->unk14 = 0;
        c->unk18 = 0;
        c->unk1C = 0;
        c->unk20 = 0;
    }
    return 1;
}
