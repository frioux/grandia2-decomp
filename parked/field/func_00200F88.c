/* near: the 0.0f is loaded inside the loop on the disc, and gcc puts div.s in the
 * delay slot of the jalr (the original never puts a divide in a slot). */
#include "common.h"

typedef struct {
    u16 id;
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
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    f32 angle;
} Slot;

extern Slot *func_00204248(s32);

void func_00200F88(MapRecord20 *records, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        MapRecord20 *from = &records[i];
//{
        f32 zero = 0.0f;
        Slot *to = func_00204248(i);
//|
        f32 zero;
        Slot *to;

        zero = 0.0f;
        to = func_00204248(i);
//}
        f32 angle;

        to->x = from->x;
        to->id = from->id;
        to->y = from->y;
        to->unk2 = from->flags & 1;
        to->z = from->z;
        to->unk14 = from->unk18;
        to->unk10 = from->unk14;
        to->unk16 = from->unk1E;
        to->angle = from->angle;
        angle = from->angle;
        to->unk18 = from->unk1C;
        angle -= (*(f32 (**)(f32)) 0x10193C)(angle / 360.0f) * 360.0f;
        if (angle < zero) {
            angle += 360.0f;
        }
        if (angle >= 180.0f) {
            angle = -(360.0f - angle);
        }
        to->dirX = -(*(f32 (**)(f32)) 0x101978)(angle * 3.14159265358979 / 180.0) * 10.0f;
        to->dirY = zero;
        to->dirZ = -(*(f32 (**)(f32)) 0x10192C)(angle * 3.14159265358979 / 180.0) * 10.0f;
    }
}
