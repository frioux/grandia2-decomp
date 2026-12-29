#include "common.h"
#include "slots.h"

typedef struct LayerSrc {
    s16 id;
    u8 kind;
    u8 pad3;
    u16 motion;
    s16 range0;
    s16 range1;
    u16 unkA;
    u16 unkC;
} LayerSrc;

typedef struct Src {
    u8 pad0[8];
    u16 flag;
    u8 padA[6];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 unk16;
    u8 pad17;
    LayerSrc layers[4];
} Src;

typedef struct Layer {
    u16 motion;
    u8 unk2;
    u8 kind0;
    u8 kind1;
    u8 unk5;
    u8 pad6[2];
    void *data;
    s16 unkC;
    u8 padE[2];
} Layer;

typedef struct Set {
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

typedef struct Obj {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x42];
    Set *set;
} Obj;

void *ChrTenantModelCreate(s16);
s32 EvtScnrFlagGet(s32, s32);
s32 ChrTrailPoolAlloc(void);
void ChrTrailReset(s32, s32);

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
