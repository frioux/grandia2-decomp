/* Creating the map's point lights from its records. */
#include "common.h"
#include "slots.h"
#include "field_light.h"
#include "field_party.h"
#include "field_tenant.h"

#define TURNS(d) ((s32)((double)(d) * 65536.0 / 360.0))

/* a point light as the map describes it */
typedef struct {
    s16 number;         /* 0: an empty record */
    u8 kind;
    s8 parentKind;      /* 1: an object, 2: a tenant, 3: a party member */
    u8 parentId;
    u8 parentPart;
    u8 flags;
    u8 pad7;
    f32 pos[3];
    f32 heading;
    f32 tilt;
    f32 intensity[2];
    f32 color[3];
    f32 spotAngle[2];
    f32 range[2];
} LightRecord;

ChrModel *FldObjGet(s32);
TenantChr *ChrTenantGet(s32);
extern void FldPointLightSetCount(s32);

/* Sets up a light from a map's description of it. */
void FldPointLightAddRecord(FieldLight *o, LightRecord *d) {
    ChrModel *follow = 0;
    TenantChr *tenant;
    FieldActor *member;
    f32 heading, tilt, x, y, z;

    o->number = d->number;
    o->kind = d->kind + 3;
    o->target = 0;
    o->flags = d->flags;
    switch (d->parentKind) {
    case 0:
        break;
    case 1:
        follow = FldObjGet(d->parentId);
        break;
    case 2:
        tenant = ChrTenantGet(d->parentId);
        if (tenant != 0) {
            follow = tenant->model;
        }
        break;
    case 3:
        member = PartyGetMemberById(d->parentId);
        if (member != 0) {
            follow = member->model;
        }
        break;
    }
    if (d->parentPart == 0) {
        o->target = follow;
    } else {
        FldPointLightAttachPart(o, follow, d->parentPart);
    }
    o->pos[0] = d->pos[0];
    o->pos[1] = d->pos[1];
    o->pos[2] = d->pos[2];
    tilt = d->tilt;
    heading = d->heading;
    x = njSin(TURNS(tilt)) * njCos(TURNS(heading));
    z = njCos(TURNS(tilt)) * njCos(TURNS(heading));
    y = -njTan(TURNS(heading)) * sqrtf(x * x + z * z);
    o->direction[0] = x;
    o->direction[2] = z;
    o->direction[1] = y;
    o->intensity[0] = d->intensity[0];
    o->intensity[1] = d->intensity[1];
    o->color[0] = d->color[0];
    o->color[1] = d->color[1];
    o->color[2] = d->color[2];
    o->spotAngle[0] = d->spotAngle[0];
    o->spotAngle[1] = d->spotAngle[1];
    o->range[0] = d->range[0];
    o->range[1] = d->range[1];
}

/* Reads the map's point lights, after the three it always has. */
void FldPointLightLoad(LightRecord *records, s32 count) {
    LightRecord *record;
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
        if (record->number == 0) {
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
