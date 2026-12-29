/* Loading the map's tenants: areas, tracks and models. */
#include "common.h"
#include "slots.h"

/* sections of the map data block (docs/map-loading.md) */
typedef struct {
    u16 id;
    s16 motion;
    f32 values[7];
    f32 points[6][3];
} MapRecord68;

typedef struct {
    u16 a[32];
    u16 b[32];
    u16 c[32];
} MapRecordC0;

typedef struct {
    u16 a;
    u16 b;
    u16 c;
} Triple;

typedef struct {
    u16 pad0;
    s16 unk2;
    s16 unk4;
    Triple entries[32];
} Slot;

typedef struct {
    u8 unk0[0x8];
    u16 flags;
    u16 more;
} Out;

typedef struct {
    u8 unk0[0x2];
    u16 kind;
    u8 unk4[0x6];
    s16 flags;
} In;

typedef struct {
    s16 id;
    u8 kind;
    u8 pad3;
    u16 motion;
    s16 range0;
    s16 range1;
    u16 unkA;
    u16 unkC;
} LayerSrc;

typedef struct {
    u8 unk0[0x8];
    u16 flag;
    u8 unkA[0x6];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 unk16;
    u8 pad17;
    LayerSrc layers[4];
} Src;

typedef struct {
    u16 motion;
    u8 unk2;
    u8 kind0;
    u8 kind1;
    u8 unk5;
    u8 unk6[0x2];
    void *data;
    s16 unkC;
} Layer;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    s16 flagId;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    s16 time;
    Layer layers[4];
    s32 handle;
} Set;

typedef struct {
    u8 unk0[0x8];
    u16 flags;
    u8 unkA[0x42];
    Set *set;
} Obj;

extern 
extern 

void ChrTenantAreaSetUsed(s32);
extern MapRecord68 *ChrTenantAreaGet(s32);
void ChrTenantTrackSetCount(s32);
extern Slot *ChrTenantTrackGet(s32);
extern void *ChrModelCreate(s32);
extern s32 MdlPoolGetModel();
extern void ModelCalcBounds();
s32 EvtScnrFlagGet(s32, s32);
s32 ChrTrailPoolAlloc(void);
void ChrTrailReset(s32, s32);

void ChrTenantAreaLoad(MapRecord68 *records, s32 count) {
    s32 i;

    ChrTenantAreaSetUsed(count);
    for (i = 0; i < count; i++) {
        MapRecord68 *from = &records[i];
        MapRecord68 *to = ChrTenantAreaGet(i);
        s32 j;
        s32 k;

        to->id = from->id;
        if (from->motion == 0) {
            to->motion = 0;
        } else {
            to->motion = from->motion + 1;
        }
        to->values[0] = from->values[0];
        to->values[1] = from->values[1];
        to->values[2] = from->values[2];
        to->values[3] = from->values[3];
        to->values[4] = from->values[4];
        to->values[5] = from->values[5];
        to->values[6] = from->values[6];
        for (j = 0; j < 6; j++) {
            for (k = 0; k < 3; k++) {
                to->points[j][k] = from->points[j][k];
            }
        }
    }
}

void ChrTenantTrackLoad(MapRecordC0 *records, s32 count) {
    s32 i;

    ChrTenantTrackSetCount(count);
    for (i = 0; i < count; i++) {
        MapRecordC0 *from = &records[i];
        Slot *to = ChrTenantTrackGet(i);
        s32 j;

        if (to == NULL) {
            break;
        }
        to->unk2 = 0;
        to->unk4 = 0;
        for (j = 0; j < 32; j++) {
            to->entries[j].a = from->a[j];
            to->entries[j].b = from->b[j];
            to->entries[j].c = from->c[j];
        }
    }
}

void ChrTenantSetFlagsFromDef(Out *out, In *in) {
    s16 f;
    u16 a, b, c, d;

    f = in->flags;
    out->more = 0;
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
    if (in->flags & 0x100) out->more |= 2;
    if (out->flags & 1) {
        out->flags |= 2;
    } else {
        out->flags &= ~2;
    }
    out->flags |= 0x1000;
    out->more |= 1;
}

void *ChrTenantModelCreate(s32 id) {
    s32 temp_v0_2;
    void *temp_v0;
    temp_v0_2 = MdlPoolGetModel(id);
    if (temp_v0_2 == 0) {
        return 0;
    }
    temp_v0 = ChrModelCreate(temp_v0_2);
    *((s32 *) (((u8 *) temp_v0) + 4)) = (s32) ((*((s32 *) (((u8 *) temp_v0) + 4))) & (~3));
    *((u16 *) (((u8 *) temp_v0) + 0x32)) = (u16) (((*((u16 *) (((u8 *) temp_v0) + 0x32))) | 0x800) & 0xFFE7);
    ModelCalcBounds(*((s32 *) (((u8 *) temp_v0) + 0x2C)), temp_v0 + 0x54, temp_v0 + 0x60);
    return temp_v0;
}

/* Copies an object's motion layers from the map's description of them. */
void ChrTenantSetupModels(s32 kind, Obj *o, Src *src) {
    Set *set = o->set;
    LayerSrc *h = &src->layers[0];
    s32 wait;
    s32 flag;
    s32 time;
    s32 n;
    s32 i;

    set->unk0 = src->unk10;
    set->unk4 = src->unk12;
    set->unk2 = src->unk14;
    set->unk6 = src->unk16;
    set->flagId = src->flag;
    set->unk7 = 5;
    set->unkA = h->range0;
    set->unkC = h->range1;
    set->unkE = h->unkA;
    set->unk10 = h->unkC;
    if (h->range0 == 0) {
        wait = 0;
    } else {
        wait = syRand() % h->range0;
    }
    if (h->range1 == 0) {
        time = wait;
    } else {
        time = wait + syRand() % h->range1;
    }
    set->time = time;
    flag = set->flagId;
    if (flag < 1000 && EvtScnrFlagGet(flag + 0xF80, 1) != 0) {
        o->flags &= ~0x1000;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        LayerSrc *ls = &src->layers[i];
        Layer *l = &set->layers[i];

        l->kind0 = ls->kind;
        if (l->kind0 != 0) {
            l->motion = ls->motion;
            l->kind1 = l->kind0;
            if (kind == 0) {
                l->data = ChrTenantModelCreate(ls->id);
            }
            l->unk5 = 0;
            n++;
            l->unk2 = 0;
        } else {
            l->data = 0;
            l->kind1 = 0;
            l->unkC = -1;
        }
    }
    if (kind != 1) {
        set->handle = 0;
        if (n >= 2) {
            set->handle = ChrTrailPoolAlloc();
            if (set->handle != 0) {
                ChrTrailReset(set->handle, 0x12C);
                NO_TAIL_CALL();
            }
        }
    }
}
