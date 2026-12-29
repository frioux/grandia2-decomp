/* Placing the map's models. */
#include "common.h"

/* section of the map data block: placed objects (docs/map-loading.md) */
typedef struct {
    s16 model;
    u16 unk2;
    u16 flags;
    u16 pad6;
    f32 x;
    f32 y;
    f32 z;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} MapRecord30;

typedef struct {
    u16 unk0;
    u16 unk2;
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    s32 rx;
    s32 ry;
    s32 rz;
    f32 sx;
    f32 sy;
    f32 sz;
    s32 unk2C;
    u16 pad30;
    u16 unk32;
    s32 pad34;
    u16 unk38;
    u8 unk3A[0x1A];
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
} Object;

extern u8 gFldModelPool[];
extern void MdlPoolSelect(void *);
extern s32 MdlPoolGetModel(s16);
extern Object *ChrModelCreate(s32);
extern void FldObjAdd(Object *);
extern void MapPolyGridAddModel(s32);

void MapModelPlace(MapRecord30 *records, s32 count) {
    s32 i;

    MdlPoolSelect(gFldModelPool);
    for (i = 0; i < count; i++) {
        MapRecord30 *record = &records[i];
        s32 model = MdlPoolGetModel(record->model);
        Object *object;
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
        object->x = record->x;
        object->unk2 = record->unk2;
        object->y = record->y;
        object->z = record->z;
        object->rx = record->rx * 65536.0 / 360.0;
        object->ry = record->ry * 65536.0 / 360.0;
        object->rz = record->rz * 65536.0 / 360.0;
        object->unk38 = 0;
        object->sx = 1.0f;
        object->sy = 1.0f;
        object->sz = 1.0f;
        if (record->flags & 0x100) {
            object->unk32 |= 0x20;
        }
        kind = record->flags & 0xE;
        if (kind != 0) {
            object->unk32 |= (kind - 1) * 4;
        } else {
            object->unk32 |= 8;
        }
        if (record->flags & 0x200) {
            object->flags |= 8;
        }
        object->unk54 = record->unk20;
        object->unk58 = record->unk24;
        object->unk5C = record->unk28;
        object->unk60 = record->unk2C;
        if (record->flags & 1) {
            object->unk32 |= 1;
            MapPolyGridAddModel(object->unk2C);
        }
    }
}
