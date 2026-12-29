/* Placing the map's treasure boxes. */
#include "common.h"
#include "field_item.h"
#include "field_model.h"
#include "field_treasure.h"

/* a treasure as the map describes it */
typedef struct {
    u16 id;
    s16 type;           /* which box or switch */
    f32 pos[3];
    f32 radius;
    f32 turn;           /* degrees */
    s16 gives[3];       /* what is inside; the first also picks a chest's model */
    u16 flag;           /* the save flag that says it has been taken */
} TreasureRecord;

extern ItemRecord *gItemTable;
extern u32 gFldTreasureNextPhase;
extern u8 gFldTreasurePool[];
void FldTreasureSetCount(s32);
FldTreasure *FldTreasureGet(s16);
void *FldTreasureModelFindById(s32);
s32 MdlPoolSelect(void *);
ChrModel *ChrModelCreate(void *);
void ModelCalcBounds(FieldNode *, f32 *, f32 *);

u8 ItemGetTreasureModel(s32 item) {
    return gItemTable[item].icon;
}

/* Sets up what lies on the floor of a map from its descriptions. */
void FldTreasurePlace(TreasureRecord *records, s32 n) {
    s32 i;
    s32 j;
    void *model;
    FldTreasureSetCount(n);
    for (i = 0; i < n; i++) {
        FldTreasure *item = FldTreasureGet(i);
        TreasureRecord *d = &records[i];
        ChrModel *fig;
        s32 id;
        item->id = d->id;
        item->lidded = 0;
        item->time = 0;
        if (gFldTreasureNextPhase > 60) {
            gFldTreasureNextPhase = 0;
        }
        switch (d->type) {
            case 0:
                item->kind = FLD_TREASURE_CHEST;
                item->lidded = 0;
                item->time = gFldTreasureNextPhase++;
                id = ItemGetTreasureModel(d->gives[0]);
                model = FldTreasureModelFindById(id);
                break;
            case 1:
                item->kind = FLD_TREASURE_CHEST;
                item->lidded = 0;
                item->time = gFldTreasureNextPhase++;
                id = 0x35;
                model = FldTreasureModelFindById(id);
                break;
            case 2:
                item->kind = FLD_TREASURE_CHEST;
                item->lidded = 1;
                id = 0x36;
                model = FldTreasureModelFindById(id);
                break;
            case 3:
                item->kind = FLD_TREASURE_CHEST;
                item->lidded = 1;
                id = 0x37;
                model = FldTreasureModelFindById(id);
                break;
            case 4:
                item->kind = FLD_TREASURE_GOLD;
                item->lidded = 1;
                id = 0x38;
                model = FldTreasureModelFindById(id);
                break;
            case 5:
                item->lidded = 0;
                item->kind = FLD_TREASURE_GOLD;
                id = 0x39;
                item->time = gFldTreasureNextPhase++;
                model = FldTreasureModelFindById(id);
                break;
            case 6:
                item->kind = FLD_TREASURE_SPINNER;
                id = 0x3D;
                model = FldTreasureModelFindById(id);
                break;
            case 7:
                item->kind = FLD_TREASURE_SWITCH;
                id = 0x3E;
                model = FldTreasureModelFindById(id);
                break;
            case 8:
                item->kind = FLD_TREASURE_SWITCH;
                id = 0x3F;
                model = FldTreasureModelFindById(id);
                break;
            case 9:
                item->kind = FLD_TREASURE_SWITCH;
                id = 0x40;
                model = FldTreasureModelFindById(id);
                break;
            case 10:
                item->kind = FLD_TREASURE_SWITCH;
                id = 0x3E;
                model = FldTreasureModelFindById(id);
                break;
            case 11:
                item->kind = FLD_TREASURE_SWITCH;
                id = 0x41;
                model = FldTreasureModelFindById(id);
                break;
            case 12:
                item->kind = FLD_TREASURE_PULSING;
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
        if (fig->root != 0) {
            fig->root->pos[0] = 0;
            fig->root->pos[1] = 0;
            fig->root->pos[2] = 0;
            fig->root->angle[0] = 0;
            fig->root->angle[1] = 0;
            fig->root->angle[2] = 0;
        }
        fig->ang[1] = (s32) ((((double) d->turn) * 65536.0) / 360.0);
        fig->flags = 0;
        ModelCalcBounds(fig->root, fig->centre, &fig->radius);
        if (item->kind < FLD_TREASURE_SPINNER) {
            f32 size = item->model->radius;
            if ((item->kind == FLD_TREASURE_CHEST) && (item->lidded == 1)) {
                item->radius = size;
            } else {
                do {
                    if (size < 30.0f) {
                        item->radius = 30.0f;
                    } else if (60.0f < size) {
                        item->radius = 60.0f;
                    } else {
                        item->radius = size;
                    }
                } while (0);
            }
        }
        if (item->kind == FLD_TREASURE_SPINNER) {
            item->radius = 20.0f;
        }
        if (item->kind > FLD_TREASURE_SPINNER) {
            item->radius = d->radius;
        }
        for (j = 0; j < 3; j++) {
            item->gives[j] = d->gives[j];
        }
        item->flag = d->flag;
    }
}
