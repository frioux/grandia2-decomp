#include "battle.h"

/* Ninja's node of a model tree. The position is reached through a union. */
typedef struct Object0010D8F0 {
    u32 evalflags;
    void *model;
    union {
        f32 v[3];
        u8 bytes[12];
    } pos;
    s32 ang[3];
    f32 scl[3];
    struct Object0010D8F0 *child;
    struct Object0010D8F0 *sibling;
} Object0010D8F0;

typedef struct {
    u8 pad0[0x20];
    Object0010D8F0 *object;
    u8 pad24[4];
    s32 motion;
    u8 pad2C[0xC];
    f32 frame;
    u8 pad3C[0x44];
    f32 position[3];        /* +0x80 */
    u8 pad8C[0x1C];
    s32 facing;             /* +0xA8 */
    u8 padAC[8];
    f32 scale[3];           /* +0xB4 */
} Unit0010D8F0;

typedef struct {
    void *vertices;
    s32 next;
    s32 count;
    s32 node;
} Walk0010D9C0;

#undef ModelCalcNodePoints
extern void ModelCalcNodePoints(Walk0010D9C0 *, Object0010D8F0 *);

/* Poses a unit's model and moves `count` vertices with the nodes they are on. */
void BtlUnitCalcModelPoints(Unit0010D8F0 *unit, void *vertices, s32 count) {
    Walk0010D9C0 walk;
    Object0010D8F0 *object = unit->object;

    object->pos.v[0] = unit->position[0];
    object->pos.v[1] = unit->position[1];
    object->pos.v[2] = unit->position[2];
    object->scl[0] = unit->scale[0];
    object->ang[1] = *(u16 *)&unit->facing;
    object->scl[1] = unit->scale[1];
    object->scl[2] = unit->scale[2];
    ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
    njUnitMatrix(0);
    (*(void (**)(f32, s32))njSetCnkMotionSlot)(unit->frame, unit->motion);
    walk.vertices = vertices;
    walk.count = count;
    walk.next = walk.node = 0;
    ModelCalcNodePoints(&walk, unit->object);
    njPopMatrixEx();
    NO_TAIL_CALL();
}
