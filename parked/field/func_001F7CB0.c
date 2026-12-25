#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Point;

typedef struct {
    Point point;
    f32 unkC;
    f32 unk10;
} Motion;

typedef struct {
    s16 id;
    s8 group;
    s8 member;
    s8 state;
    s8 unk5;
    s16 unk6;
    u8 pad8[4];
    Motion motion;
} Character;

extern Character *func_001F6940(void);
extern void func_001F6A20(s32, s32);
extern void func_001F6AF8(Character *);

s16 func_001F7CB0(Point *point, f32 first, f32 second) {
    Character *character;
    Motion *motion;

    if (point->x == 0.0f && point->y == 0.0f && point->z == 0.0f) {
        func_001F6A20(3, 2);
        return 0;
    }
    character = func_001F6940();
    character->group = 3;
    character->member = 2;
    character->state = 0;
    character->unk5 = 0;
    character->unk6 = 0;
    motion = &character->motion;
//{
    motion->point.x = point->x;
    motion->point.y = point->y;
    motion->point.z = point->z;
//|
    {
        f32 *from = &point->x;
        f32 *to = &motion->point.x;

        *to = *from++;
        to[1] = from[0];
        to[2] = from[1];
    }
//|
    {
        f32 *from = &point->x;

        motion->point.x = *from++;
        motion->point.y = from[0];
        motion->point.z = from[1];
    }
//}
//{
    motion->unk10 = second;
    motion->unkC = first;
//|
    motion->unkC = first;
    motion->unk10 = second;
//}
    func_001F6AF8(character);
    return character->id;
}
