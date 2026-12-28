#include "common.h"

/* a point of the map file */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} PointRecord;

typedef struct {
    s32 kind;
    f32 x;
    f32 pad8;
    f32 y;
    f32 z;
} Node;

typedef struct {
    f32 x;
    f32 pad4;
    f32 y;
    f32 z;
} Position;

extern Node *MapWallAllocCylinder(void);
extern void func_001DB830(Node *);

void MapWallBuildCylinders(PointRecord *record, s32 count) {
    PointRecord *copy;
    PointRecord **through;

    if (count > 0) {
        do {
        Node *node = MapWallAllocCylinder();
        Position *position = (Position *) &node->x;

        count--;
        node->kind = 2;
        position->z = record->z;
        /* the copies emit nothing; they keep the count's register */
        copy = record;
        through = &copy;
        node->x = copy->x;
        position->pad4 = 0;
        position->y = (*through)->y;
        record++;
        func_001DB830(node);
        } while (count != 0);
    }
}
