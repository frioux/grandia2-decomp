/* Creating the map's point lights from its records. */
#include "common.h"
#include "slots.h"

#define TURNS(d) ((s32)((double)(d) * 65536.0 / 360.0))

typedef struct {
    u16 id;
    u8 kind;
    s8 target;
    u8 number;
    u8 part;
    u8 flags;
    u8 pad7;
    f32 pos[3];
    f32 heading;
    f32 tilt;
    f32 v1C[2];
    f32 v24[5];
    f32 v38[2];
} Desc;

typedef struct {
    u16 id;
    u8 kind;
    u8 flags;
    f32 pos[3];
    f32 dir[3];
    f32 v1C[2];
    f32 v24_pad[1];
    f32 v28[5];
    f32 v3C[2];
    void *follow;
} Light;

typedef struct {
    u8 unk0[0xC];
    void *model;
    u8 unk10[0x14];
    void *model24;
} Holder;

typedef struct {
    s16 kind;
    u8 data[0x3E];
} ActorRecord;

void *FldObjGet(s32);
Holder *ChrTenantGet(s32);
Holder *PartyGetMemberById(s32);
void FldPointLightAttachPart(Light *, void *, s32);
extern void FldPointLightSetCount(s32);
extern s32 FldPointLightGet(s32);

/* Sets up a light from a map's description of it. */
void FldPointLightAddRecord(Light *o, Desc *d) {
    void *follow = 0;
    Holder *h;
    f32 heading, tilt, x, y, z;

    o->id = d->id;
    o->kind = d->kind + 3;
    o->follow = 0;
    o->flags = d->flags;
    switch (d->target) {
    case 0:
        break;
    case 1:
        follow = FldObjGet(d->number);
        break;
    case 2:
        h = ChrTenantGet(d->number);
        if (h != 0) {
            follow = h->model;
        }
        break;
    case 3:
        h = PartyGetMemberById(d->number);
        if (h != 0) {
            follow = h->model24;
        }
        break;
    }
    if (d->part == 0) {
        o->follow = follow;
    } else {
        FldPointLightAttachPart(o, follow, d->part);
    }
    o->pos[0] = d->pos[0];
    o->pos[1] = d->pos[1];
    o->pos[2] = d->pos[2];
    tilt = d->tilt;
    heading = d->heading;
    x = njSin(TURNS(tilt)) * njCos(TURNS(heading));
    z = njCos(TURNS(tilt)) * njCos(TURNS(heading));
    y = -njTan(TURNS(heading)) * sqrtf(x * x + z * z);
    o->dir[0] = x;
    o->dir[2] = z;
    o->dir[1] = y;
    o->v3C[0] = d->v1C[0];
    o->v3C[1] = d->v1C[1];
    o->v28[0] = d->v24[0];
    o->v28[1] = d->v24[1];
    o->v28[2] = d->v24[2];
    o->v28[3] = d->v24[3];
    o->v28[4] = d->v24[4];
    o->v1C[0] = d->v38[0];
    o->v1C[1] = d->v38[1];
}

void FldPointLightLoad(ActorRecord *records, s32 count) {
    ActorRecord *record;
    s32 empty = 0;
    s32 i = 0;
    s32 slot;

    if (count > 0x20) {
        count = 0x20;
    }
    FldPointLightSetCount(count + 3);
    if (records == NULL) {
        return;
    }
    slot = 3;
    for (i = 0; i < count; i++) {
        record = &records[i];
        if (record->kind == 0) {
            empty++;
        } else {
            FldPointLightAddRecord(FldPointLightGet(slot), record);
            slot++;
        }
    }
    if (empty != 0) {
        for (i = 0; i < empty; i++) {
            FldPointLightAddRecord(FldPointLightGet(slot), record);
            slot++;
        }
    }
}
