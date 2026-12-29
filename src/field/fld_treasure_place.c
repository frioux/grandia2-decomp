/* Placing the map's treasure boxes. */
#include "common.h"

typedef struct {
    u8 unk0[0xC];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Turns;

typedef struct {
    u8 unk0[0x4];
    s32 unk4;
    f32 pos[3];
    u8 unk14[0x4];
    s32 turn;
    u8 unk1C[0x10];
    Turns *turns;
    u8 unk30[0x24];
    u8 unk54[0xC];
    f32 size;
} Fig;

typedef struct {
    u16 unk0;
    u16 id;
    s8 kind;
    s8 keep;
    u16 unk6;
    u16 state;
    s16 time;
    f32 height;
    Fig *model;
    u16 data[3];
    u16 pad1A;
} Item;

typedef struct {
    u16 id;
    s16 type;
    f32 pos[3];
    f32 height;
    f32 turn;
    s16 arg;
    u16 data2[2];
    u16 last;
} Desc;

extern s32 gItemTable;
extern u32 gFldTreasureNextPhase;
extern u8 gFldTreasurePool[];
void FldTreasureSetCount(s32);
Item *FldTreasureGet(s16);
void *FldTreasureModelFindById(s32);
s32 MdlPoolSelect(void *);
Fig *ChrModelCreate(void *);
void ModelCalcBounds(Turns *, u8 *, f32 *);

u8 ItemGetTreasureModel(s32 arg0) {
    return *(u8 *)((u8 *)(((arg0 * 0x50) + gItemTable)) + 0x3C);
}

/* Sets up what lies on the floor of a map from its descriptions. */
void FldTreasurePlace(Desc *descs, s32 n) {
    s32 i;
    s32 j;
    void *model;
    FldTreasureSetCount(n);
    for (i = 0; i < n; i++) {
        Item *item = FldTreasureGet(i);
        Desc *d = &descs[i];
        Fig *fig;
        s32 id;
        item->id = d->id;
        item->keep = 0;
        item->time = 0;
        if (gFldTreasureNextPhase > 60) {
            gFldTreasureNextPhase = 0;
        }
        switch (d->type) {
            case 0:
                item->kind = 0;
                item->keep = 0;
                item->time = gFldTreasureNextPhase++;
                id = ItemGetTreasureModel(d->arg);
                model = FldTreasureModelFindById(id);
                break;
            case 1:
                item->kind = 0;
                item->keep = 0;
                item->time = gFldTreasureNextPhase++;
                id = 0x35;
                model = FldTreasureModelFindById(id);
                break;
            case 2:
                item->kind = 0;
                item->keep = 1;
                id = 0x36;
                model = FldTreasureModelFindById(id);
                break;
            case 3:
                item->kind = 0;
                item->keep = 1;
                id = 0x37;
                model = FldTreasureModelFindById(id);
                break;
            case 4:
                item->kind = 1;
                item->keep = 1;
                id = 0x38;
                model = FldTreasureModelFindById(id);
                break;
            case 5:
                item->keep = 0;
                item->kind = 1;
                id = 0x39;
                item->time = gFldTreasureNextPhase++;
                model = FldTreasureModelFindById(id);
                break;
            case 6:
                item->kind = 2;
                id = 0x3D;
                model = FldTreasureModelFindById(id);
                break;
            case 7:
                item->kind = 3;
                id = 0x3E;
                model = FldTreasureModelFindById(id);
                break;
            case 8:
                item->kind = 3;
                id = 0x3F;
                model = FldTreasureModelFindById(id);
                break;
            case 9:
                item->kind = 3;
                id = 0x40;
                model = FldTreasureModelFindById(id);
                break;
            case 10:
                item->kind = 3;
                id = 0x3E;
                model = FldTreasureModelFindById(id);
                break;
            case 11:
                item->kind = 3;
                id = 0x41;
                model = FldTreasureModelFindById(id);
                break;
            case 12:
                item->kind = 4;
                id = 0x42;
                model = FldTreasureModelFindById(id);
                break;
        }
        if (model == 0) {
            item->model = 0;
            continue;
        }
        MdlPoolSelect(gFldTreasurePool);
        item->state = 3;
        fig = ChrModelCreate(model);
        fig->pos[0] = d->pos[0];
        item->model = fig;
        fig->pos[1] = d->pos[1];
        fig->pos[2] = d->pos[2];
        if (fig->turns != 0) {
            fig->turns->unkC = 0;
            fig->turns->unk10 = 0;
            fig->turns->unk14 = 0;
            fig->turns->unk18 = 0;
            fig->turns->unk1C = 0;
            fig->turns->unk20 = 0;
        }
        fig->turn = (s32) ((((double) d->turn) * 65536.0) / 360.0);
        fig->unk4 = 0;
        ModelCalcBounds(fig->turns, fig->unk54, &fig->size);
        if (item->kind < 2) {
            f32 size = item->model->size;
            if ((item->kind == 0) && (item->keep == 1)) {
                item->height = size;
            } else {
                do {
                    if (size < 30.0f) {
                        item->height = 30.0f;
                    } else if (60.0f < size) {
                        item->height = 60.0f;
                    } else {
                        item->height = size;
                    }
                } while (0);
            }
        }
        if (item->kind == 2) {
            item->height = 20.0f;
        }
        if (item->kind > 2) {
            item->height = d->height;
        }
        for (j = 0; j < 3; j++) {
            item->data[j] = ((u16 *) (&d->arg))[j];
        }
        item->unk6 = d->last;
    }
}
