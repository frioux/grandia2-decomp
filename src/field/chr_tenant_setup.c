/* Setting up the tenants of a loaded map. */
#include "common.h"

typedef struct {
    u8 unk0[0x8];
    f32 pos[3];
    u8 unk14[0x4];
    s32 heading;
} Model;

typedef struct {
    Model *model;
    u8 unk4[0xC];
} Part;

typedef struct {
    u8 unk0[0x1C];
    Model *model;
    u8 unk20[0xC];
    Part parts[2];
    u8 unk4C[0x8];
    s32 shadow;
} Set;

typedef struct {
    u8 unk0[0x14];
    f32 x;
    f32 y;
    f32 z;
} Place;

typedef struct {
    u8 unk0[0x4];
    s16 time;
    u8 unk6[0x2];
    u16 flags;
    u8 unkA[0x2];
    Model *model;
    u8 unk10[0x4];
    f32 move[4];
    s32 heading;
    u8 unk28[0x1C];
    s8 place;
    u8 unk45[0x7];
    Set *set;
    u8 unk50[0x50];
    Place *places[5];
    s32 unkB4;
    s32 unkB8;
} Obj;

typedef struct {
    u8 unk0[0xC];
    f32 turn;
} Desc;

void ChrTenantSlotsMoveCancel(Obj *);
void ChrTenantSetFlagsFromDef(Obj *, Desc *);
void ChrTenantSetupModels(s32, Obj *, Desc *);
void ChrTrailFill(s32, f32 *, s32);
extern void ChrTenantSetCount(s32);
extern s32 ChrTenantGet(s32);
extern void ChrTenantSetupRecord(s32, s32);
extern void MdlPoolSelect(s32 *);
extern s32 gFieldMapModelPool;

/* Puts an enemy back at its place as its description says. */
void ChrTenantSetup(Obj *o, Desc *d) {
    Set *set;
    Model *m;
    Part *part;
    Place *p;
    s32 shadow;
    s32 i;

    if (o->flags & 0x10) {
        ChrTenantSlotsMoveCancel(o);
        o->time = 0;
        o->heading = (double)d->turn * 65536.0 / 360.0;
        o->move[0] = 0.0f;
        o->move[1] = 0.0f;
        o->move[2] = 0.0f;
        o->move[3] = 0.0f;
        o->unkB4 = 0;
        o->unkB8 = 0;
        ChrTenantSetFlagsFromDef(o, d);
        set = o->set;
        ChrTenantSetupModels(1, o, d);
        m = set->model;
        shadow = set->shadow;
        m->heading = 0x8000 + o->heading;
        o->model = m;
        p = o->places[o->place];
        m->pos[0] = p->x;
        m->pos[1] = p->y;
        m->pos[2] = p->z;
        o->move[1] = 0.0f;
        o->move[2] = 0.0f;
        o->move[3] = 0.0f;
        part = (Part *)((u8 *)set + 0x2C);
        for (i = 2; i >= 0; i--, part++) {
            if (part->model != 0) {
                part->model->pos[0] = m->pos[0];
                part->model->pos[1] = m->pos[1];
                part->model->pos[2] = m->pos[2];
            }
        }
        if (shadow != 0) {
            ChrTrailFill(shadow, m->pos, 0);
            NO_TAIL_CALL();
        }
    }
}

void ChrTenantSetupAll(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;

    var_s1 = arg0;
    ChrTenantSetCount(arg1);
    var_s0 = 0;
    MdlPoolSelect(&gFieldMapModelPool);
    if (arg1 > 0) {
        do {
            temp_v0 = ChrTenantGet(var_s0);
            var_s0 += 1;
            ChrTenantSetupRecord(temp_v0, var_s1);
            var_s1 += 0x78;
        } while (var_s0 < arg1);
    }
}
