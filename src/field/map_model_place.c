/* Placing the map's models. */
#include "common.h"
#include "field_model.h"

/* a placed model as the map describes it */
typedef struct {
    s16 model;
    u16 id;
    u16 flags;          /* 1: collides; 0xE: the light mode; 0x100: lit by its colour */
    u16 pad6;
    f32 pos[3];
    f32 angle[3];       /* degrees */
    f32 centre[3];      /* its bounds */
    f32 radius;
} ModelRecord;

extern u8 gFldModelPool[];
extern void MdlPoolSelect(void *);
extern s32 MdlPoolGetModel(s16);
extern ChrModel *ChrModelCreate(s32);
extern void FldObjAdd(ChrModel *);
extern void MapPolyGridAddModel(FieldNode *);

/* Adds the map's models to the objects, and those that collide to the grid. */
void MapModelPlace(ModelRecord *records, s32 count) {
    s32 i;

    MdlPoolSelect(gFldModelPool);
    for (i = 0; i < count; i++) {
        ModelRecord *record = &records[i];
        s32 model = MdlPoolGetModel(record->model);
        ChrModel *object;
        s32 kind;

        if (model == 0) {
            continue;
        }
        object = ChrModelCreate(model);
        FldObjAdd(object);
        if (!(record->flags & 1)) {
            object->flags &= ~1;
            object->flags &= ~2;
        } else {
            object->flags |= 7;
        }
        object->unk0 = 0;
        object->pos[0] = record->pos[0];
        object->id = record->id;
        object->pos[1] = record->pos[1];
        object->pos[2] = record->pos[2];
        object->ang[0] = record->angle[0] * 65536.0 / 360.0;
        object->ang[1] = record->angle[1] * 65536.0 / 360.0;
        object->ang[2] = record->angle[2] * 65536.0 / 360.0;
        object->motion = 0;
        object->scl[0] = 1.0f;
        object->scl[1] = 1.0f;
        object->scl[2] = 1.0f;
        if (record->flags & 0x100) {
            object->attr |= 0x20;
        }
        kind = record->flags & 0xE;
        if (kind != 0) {
            object->attr |= (kind - 1) * 4;
        } else {
            object->attr |= 8;
        }
        if (record->flags & 0x200) {
            object->flags |= 8;
        }
        object->centre[0] = record->centre[0];
        object->centre[1] = record->centre[1];
        object->centre[2] = record->centre[2];
        object->radius = record->radius;
        if (record->flags & 1) {
            object->attr |= 1;
            MapPolyGridAddModel(object->root);
        }
    }
}
