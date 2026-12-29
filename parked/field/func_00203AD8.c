/* score 240. One load of a description field is scheduled earlier. */
#include "common.h"

typedef struct Desc {
    u16 id;
    u16 kind;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    s32 unkC;
    u16 unk10;
    u16 unk12;
    f32 unk14;
    f32 rate;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    s16 target;
    s16 part;
    s16 whole;
    s16 half;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    s16 follow;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 turn[4];
    f32 unk58;
    u8 pad5C[8];
    f32 unk64;
    f32 unk68;
    f32 unk6C;
} Desc;

typedef struct Piece {
    u8 unk0;
    u8 pad1[3];
    s32 unk4[5];
    s32 unk18;
    u8 pad1C[8];
} Piece;

typedef struct Ring {
    s32 count;
    void *model;
    void *link;
} Ring;

typedef struct Emitter {
    u16 flags;
    u16 id;
    u16 kind;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    s16 count;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    s32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    u8 pad38[0xC];
    s32 turn[4];
    f32 unk54;
    f32 rate;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    Ring *ring;
    s32 unk70;
    u16 unk74;
    u16 unk76;
    u8 pad78[0x44];
    Piece *pieces;
    u8 padC0[0x10];
} Emitter;

typedef struct Holder {
    u8 pad0[0xC];
    void *model;
    u8 pad10[0x14];
    void *model24;
} Holder;

void ParticleEmitterSetCount(s32);
Emitter *ParticleEmitterGet(s32);
Piece *func_00228740(s32);
void *FldObjGet(s32);
Holder *ChrTenantGetChecked(s32);
Holder *PartyGetMemberById(s32);
void *ChrModelFindPart(void *, s32);
Ring *PartTexFind(void *);
Ring *PartTexFindFree(void);

#define TURNS(d) ((s32)((double)(d) * 65536.0 / 360.0))

/* Sets up the particle emitters from a map's descriptions of them. */
void ParticleEmitterLoad(Desc *descs, s32 n) {
    s32 i, j;

    ParticleEmitterSetCount(n);
    for (i = 0; i < n; i++) {
        Desc *d = &descs[i];
        Emitter *e = ParticleEmitterGet(i);
        void *model;
        void *part;

        e->unk20 = 0;
        e->flags = 0x20;
        e->unk70 = d->unkC;
        e->unk54 = d->unk14;
        e->id = d->id;
        e->unk6 = 0;
        e->rate = d->rate;
        e->unk8 = d->unk4;
        e->unkA = d->unk6;
        e->count = e->rate * (d->whole + (d->half >> 1));
        e->unk5C = d->unk1C;
        e->unk60 = d->unk20;
        e->unk64 = d->unk24;
        e->kind = d->kind | 0x10;
        e->unk12 = d->unk30;
        e->unk14 = d->unk32;
        e->unk16 = d->unk34;
        e->unkE = d->unk8;
        e->unk2C = d->unk64;
        e->unk10 = d->unkA;
        e->unk30 = d->unk68;
        e->unk74 = d->unk10;
        e->unk34 = d->unk6C;
        e->unk76 = d->unk12;
        e->unk18 = d->whole;
        e->unk1A = d->half;
        e->unk1C = (s32)d->unk38;
        e->unk1E = (s32)d->unk3C;
        e->unk24 = d->unk40;
        e->unk28 = d->unk44;
        e->turn[0] = TURNS(d->turn[0]);
        e->turn[1] = TURNS(d->turn[1]);
        e->turn[2] = TURNS(d->turn[2]);
        e->turn[3] = TURNS(d->turn[3]);
        e->pieces = func_00228740(e->count);
        if (e->pieces == 0) {
            e->count = 0;
        }
        e->unk68 = d->unk58;
        for (j = 0; j < e->count; j++) {
            Piece *p = &e->pieces[j];

            p->unk0 = 0;
            p->unk4[0] = 0;
            p->unk4[1] = 0;
            p->unk4[2] = 0;
            p->unk4[3] = 0;
            p->unk4[4] = 0;
            p->unk18 = 0;
        }
        e->ring = 0;
        if (d->follow != 0) {
            Ring *ring;

            switch (d->follow) {
            case 1:
                model = FldObjGet(d->target);
                break;
            case 2:
                model = ChrTenantGetChecked(d->target)->model;
                break;
            case 3:
                model = PartyGetMemberById(d->target)->model24;
                break;
            }
            part = ChrModelFindPart(model, d->part);
            if (part != 0) {
                ring = PartTexFind(part);
                if (ring == 0) {
                    ring = PartTexFindFree();
                    ring->link = part;
                    ring->model = model;
                }
                e->ring = ring;
                ring->count++;
            }
        }
    }
}
