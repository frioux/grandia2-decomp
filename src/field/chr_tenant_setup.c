/* Setting up the tenants of a loaded map. */
#include "common.h"
#include "field_tenant.h"

void ChrTenantSlotsMoveCancel(TenantChr *);
void ChrTenantSetFlagsFromDef(TenantChr *, TenantDef *);
void ChrTenantSetupModels(s32, TenantChr *, TenantDef *);
#include "field_trail.h"
extern void ChrTenantSetCount(s32);
TenantChr *ChrTenantGet(s32);
extern void ChrTenantSetupRecord(TenantChr *, TenantDef *);
extern void MdlPoolSelect(s32 *);
extern s32 gFieldMapModelPool;

/* Puts a tenant with parts back where it started, as its description says. */
void ChrTenantSetup(TenantChr *o, TenantDef *d) {
    TenantRecord *record;
    FieldActorModel *m;
    ChrTenantArea *p;
    s32 shadow;
    s32 i;

    if (o->flags & TENANT_HAS_PARTS) {
        ChrTenantSlotsMoveCancel(o);
        o->aiState = TENANT_AI_FIRST;
        o->dir = (double)d->turn * 65536.0 / 360.0;
        o->speed = 0.0f;
        o->vel[0] = 0.0f;
        o->vel[1] = 0.0f;
        o->vel[2] = 0.0f;
        o->area = 0;
        o->moves = 0;
        ChrTenantSetFlagsFromDef(o, d);
        record = o->record;
        ChrTenantSetupModels(1, o, d);
        m = record->parts[0].model;
        shadow = record->trail;
        m->ang[1] = 0x8000 + o->dir;
        o->model = m;
        p = o->areas[o->set];
        m->pos[0] = p->home[0];
        m->pos[1] = p->home[1];
        m->pos[2] = p->home[2];
        o->vel[0] = 0.0f;
        o->vel[1] = 0.0f;
        o->vel[2] = 0.0f;
        for (i = 1; i < 4; i++) {
            FieldActorModel *part = record->parts[i].model;

            if (part != 0) {
                part->pos[0] = m->pos[0];
                part->pos[1] = m->pos[1];
                part->pos[2] = m->pos[2];
            }
        }
        if (shadow != 0) {
            ChrTrailFill((ChrTrail *) shadow, (TrailPos *) m->pos, 0);
            NO_TAIL_CALL();
        }
    }
}

/* makes the tenants of a map from their descriptions */
void ChrTenantSetupAll(TenantDef *defs, s32 count) {
    s32 i;

    ChrTenantSetCount(count);
    MdlPoolSelect(&gFieldMapModelPool);
    for (i = 0; i < count; i++) {
        ChrTenantSetupRecord(ChrTenantGet(i), &defs[i]);
    }
}
