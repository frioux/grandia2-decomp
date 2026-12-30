/* Loading the map's tenants: areas, tracks and models. */
#include "common.h"
#include "slots.h"
#include "field_tenant.h"
#include "field_obj.h"

/* sections of the map data block (docs/map-loading.md) */
typedef struct {
    u16 a[32];
    u16 b[32];
    u16 c[32];
} TenantTrackRecord;

void ChrTenantTrackSetCount(s32);
ChrTenantTrack *ChrTenantTrackGet(s32);
extern FieldActorModel *ChrModelCreate(s32);
extern s32 MdlPoolGetModel();
extern void ModelCalcBounds();
s32 EvtScnrFlagGet(s32, s32);
s32 ChrTrailPoolAlloc(void);
void ChrObjSetMotionMapLoad(FieldObj2 *, s16, f32);
void *ChrTenantModelSetAlloc(void);
#include "field_trail.h"

/* reads the map's tenant areas */
void ChrTenantAreaLoad(ChrTenantArea *records, s32 count) {
    s32 i;

    ChrTenantAreaSetUsed(count);
    for (i = 0; i < count; i++) {
        ChrTenantArea *from = &records[i];
        ChrTenantArea *to = ChrTenantAreaGet(i);
        s32 j;
        s32 k;

        to->id = from->id;
        if (from->motion == 0) {
            to->motion = 0;
        } else {
            to->motion = from->motion + 1;
        }
        to->box[0] = from->box[0];
        to->box[1] = from->box[1];
        to->box[2] = from->box[2];
        to->box[3] = from->box[3];
        to->home[0] = from->home[0];
        to->home[1] = from->home[1];
        to->home[2] = from->home[2];
        for (j = 0; j < 6; j++) {
            for (k = 0; k < 3; k++) {
                to->points[j][k] = from->points[j][k];
            }
        }
    }
}

/* reads the map's tenant scripts */
void ChrTenantTrackLoad(TenantTrackRecord *records, s32 count) {
    s32 i;

    ChrTenantTrackSetCount(count);
    for (i = 0; i < count; i++) {
        TenantTrackRecord *from = &records[i];
        ChrTenantTrack *to = ChrTenantTrackGet(i);
        s32 j;

        if (to == NULL) {
            break;
        }
        to->unk2 = 0;
        to->unk4 = 0;
        for (j = 0; j < 32; j++) {
            to->commands[j].op = from->a[j];
            to->commands[j].arg2 = from->b[j];
            to->commands[j].arg3 = from->c[j];
        }
    }
}

/* a tenant's flags, from those of its description */
void ChrTenantSetFlagsFromDef(TenantChr *out, TenantDef *in) {
    s16 f;
    u16 a, b, c, d;

    f = in->flags;
    out->flags2 = 0;
    a = 0xCAF & ~(f & 1);
    b = a & 0xC8F;
    if (!(f & 2)) b = a;
    c = b & 0xCAD;
    if (!(f & 4)) c = b;
    d = c & 0xCAB;
    if (!(f & 0x20)) d = c;
    out->flags = d;
    out->flags |= in->kind << 4;
    if (in->flags & 0x80) {
        out->flags &= ~0x200;
    } else {
        out->flags |= 0x200;
    }
    if (in->flags & 8) out->flags &= ~8;
    if (in->flags & 4) out->flags &= ~0x400;
    if (in->flags & 0x40) out->flags &= ~0x800;
    if (in->flags & 0x100) out->flags2 |= 2;
    if (out->flags & 1) {
        out->flags |= 2;
    } else {
        out->flags &= ~2;
    }
    out->flags |= 0x1000;
    out->flags2 |= 1;
}

/* A tenant's model from the map's pool, or 0. */
FieldActorModel *ChrTenantModelCreate(s32 id) {
    s32 model = MdlPoolGetModel(id);
    FieldActorModel *o;

    if (model == 0) {
        return 0;
    }
    o = ChrModelCreate(model);
    o->flags &= ~3;
    o->attr = (o->attr | 0x800) & 0xFFE7;
    ModelCalcBounds(o->root, o->centre, &o->radius);
    return o;
}

/* Copies an object's motion layers from the map's description of them. */
void ChrTenantSetupModels(s32 kind, TenantChr *o, TenantDef *src) {
    TenantRecord *set = o->record;
    TenantDefPart *h = &src->parts[0];
    s32 wait;
    s32 flag;
    s32 time;
    s32 n;
    s32 i;

    set->formation = src->formation;
    set->fov = src->fov;
    set->range = src->range;
    set->unk6 = src->unk16;
    set->flagId = src->flagId;
    set->senses = TENANT_SENSE_HEARING | TENANT_SENSE_SIGHT;
    set->soundWait = h->soundWait;
    set->soundWaitRange = h->soundWaitRange;
    set->sound = h->sound;
    set->alertSound = h->unkC;
    if (h->soundWait == 0) {
        wait = 0;
    } else {
        wait = syRand() % h->soundWait;
    }
    if (h->soundWaitRange == 0) {
        time = wait;
    } else {
        time = wait + syRand() % h->soundWaitRange;
    }
    set->soundTimer = time;
    flag = set->flagId;
    if (flag < 1000 && EvtScnrFlagGet(flag + 0xF80, 1) != 0) {
        o->flags &= ~TENANT_PRESENT;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        TenantDefPart *ls = &src->parts[i];
        TenantPart *l = &set->parts[i];

        l->type = ls->type;
        if (l->type != 0) {
            l->motion = ls->motion;
            l->curType = l->type;
            if (kind == 0) {
                l->model = ChrTenantModelCreate(ls->id);
            }
            l->gap = 0;
            n++;
            l->drift = 0;
        } else {
            l->model = 0;
            l->curType = 0;
            l->moveCmd = -1;
        }
    }
    if (kind != 1) {
        set->trail = 0;
        if (n >= 2) {
            set->trail = ChrTrailPoolAlloc();
            if (set->trail != 0) {
                ChrTrailReset((ChrTrail *) set->trail, 0x12C);
                NO_TAIL_CALL();
            }
        }
    }
}

/* Sets up an enemy from its description in the map. */
void ChrTenantSetupRecord(TenantChr *o, TenantDef *d) {
    TenantDefSlot *slots = d->slots;
    FieldActorModel *m;
    s32 i;
    s32 j;

    o->kind = 0x15;
    o->no = d->id;
    o->aiState = 0;
    o->dir = (double)d->turn * 65536.0 / 360.0;
    o->speed = 0.0f;
    o->model = 0;
    o->vel[0] = 0.0f;
    o->vel[1] = 0.0f;
    o->vel[2] = 0.0f;
    o->area = 0;
    o->moves = 0;
    o->message = d->unk6;
    ChrTenantSetFlagsFromDef(o, d);
    o->record = 0;
    o->aiFlags = 0;
    for (i = 0; i < 4; i++) {
        o->areas[i] = ChrTenantAreaGet(slots[i].place);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0;; j++) {
            if (j >= 5) {
                break;
            }
            __asm__("" : : "r"(j), "r"(j)); /* j in $s0, as the disc */
            o->scripts[i][j] = ChrTenantTrackGet(slots[i].link[j]);
        }
    }
    if (o->flags & TENANT_HAS_PARTS) {
        TenantRecord *made = ChrTenantModelSetAlloc();

        o->record = made;
        ChrTenantSetupModels(0, o, d);
        m = made->parts[0].model;
    } else {
        m = ChrTenantModelCreate(d->model);
    }
    if (m != 0) {
        f32 *q;
        TenantRecord *set;

        m->ang[1] = o->dir + 0x8000;
        o->model = m;
        do {
            m->unk0 = 0;
            m->id = d->id + 1000;
            m->ang[1] = o->dir + 0x8000;
            if (o->flags2 & TENANT2_STANCE) {
                ChrObjSetMotionMapLoad((FieldObj2 *) m, 4, 0.0f);
            } else {
                ChrObjSetMotionMapLoad((FieldObj2 *) m, 1, 0.0f);
            }
            set = o->record;
            q = o->areas[0]->home;
            m->pos[0] = q[0];
            m->pos[1] = q[1];
            m->pos[2] = q[2];
        } while (0);
        if (set != 0) {
            for (i = 1; i < 4; i++) {
                FieldActorModel *part = set->parts[i].model;

                if (part != 0) {
                    part->pos[0] = m->pos[0];
                    part->pos[1] = m->pos[1];
                    part->pos[2] = m->pos[2];
                }
            }
            __asm__("" : : : "memory");
            if (set->trail != 0) {
                ChrTrailFill((ChrTrail *) set->trail, (TrailPos *) m->pos, o->aiState);
            }
        }
    }
    o->set = 0;
    o->state = 0;
    o->pc = 0;
    o->wait = 0;
    if (o->flags & TENANT_HAS_PARTS) {
        f32 reach = m->radius * 0.5f;

        o->radius = reach;
        if (100.0f < reach) {
            o->radius = 100.0f;
        }
        if (reach < 40.0f) {
            o->radius = 40.0f;
        }
    } else {
        o->radius = 40.0f;
    }
    o->vel[0] = 0.0f;
    o->vel[1] = 0.0f;
    o->vel[2] = 0.0f;
}
