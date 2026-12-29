/* Loading the map's entrances; its own file for the pragma. */
#include "common.h"
#include "slots.h"
#include "field_entrance.h"

typedef struct {
    union {
        u16 id;
        u8 bytes[2];
    } head;
    u16 pad2;
    f32 pos[3];
    f32 angle;
    f32 unk14;          /* copied to EntryPoint.unk10, never read */
    u16 arrival;
    u16 flags;
    u16 walkFrames;
    u16 fadeFrames;
} EntranceRecord;

EntryPoint *MapEntranceGet(s32);

/* Reads the map's entrances and works out the way each faces. */
void MapEntranceLoad(EntranceRecord *records, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        EntranceRecord *from = &records[i];
        EntryPoint *to = MapEntranceGet(i);
        f32 angle;

        to->id = from->head.id;
        to->pos[0] = from->pos[0];
        to->pos[1] = from->pos[1];
        to->flag = from->flags & 1;
        to->pos[2] = from->pos[2];
        to->arrival = from->arrival;
        to->unk10 = from->unk14;
        to->fadeFrames = from->fadeFrames;
        to->angle = from->angle;
        angle = from->angle;
        to->walkFrames = from->walkFrames;
        angle -= floorf(angle / 360.0f) * 360.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle >= 180.0f) {
            angle = -(360.0f - angle);
        }
        to->dir[0] = -sinf(angle * 3.141592 / 180.0) * 10.0f;
        to->dir[1] = 0.0f;
        to->dir[2] = -cosf(angle * 3.141592 / 180.0) * 10.0f;
    }
}
