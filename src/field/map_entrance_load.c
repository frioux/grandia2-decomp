/* Loading the map's entrances; its own file for the pragma. */
#pragma cc 991111-01
#include "common.h"
#include "slots.h"

typedef struct {
    union {
        u16 id;
        u8 bytes[2];        
    } head;
    u16 pad2;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 unk14;
    u16 unk18;
    u16 flags;
    u16 unk1C;
    u16 unk1E;
} MapRecord20;

typedef struct {
    u16 id;
    s16 unk2;
    f32 x;
    f32 y;
    f32 z;
    f32 unk10;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u8 unk1A[0x2];
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    f32 angle;
} Slot;

extern Slot *MapEntranceGet(s32);

void MapEntranceLoad(MapRecord20 *records, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        MapRecord20 *from = &records[i];
        Slot *to = MapEntranceGet(i);
        f32 angle;

        to->id = from->head.id;
        to->x = from->x;
        to->y = from->y;
        to->unk2 = from->flags & 1;
        to->z = from->z;
        to->unk14 = from->unk18;
        to->unk10 = from->unk14;
        to->unk16 = from->unk1E;
        to->angle = from->angle;
        angle = from->angle;
        to->unk18 = from->unk1C;
        angle -= floorf(angle / 360.0f) * 360.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle >= 180.0f) {
            angle = -(360.0f - angle);
        }
        to->dirX = -sinf(angle * 3.141592 / 180.0) * 10.0f;
        to->dirY = 0.0f;
        to->dirZ = -cosf(angle * 3.141592 / 180.0) * 10.0f;
    }
}
