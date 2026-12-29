#include "common.h"

typedef struct Part {
    u8 pad[8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad14[0x18];
    struct Part *child;
    struct Part *next;
} Part;

typedef struct {
    u8 pad[0x2C];
    Part *model;
} Owner;

typedef struct {
    f32 x;
    f32 z;
} Point;

extern void BtlPartyCreate(Point *points);
extern void BtlEnemiesCreate(Point *points);
extern void BtlUnitsFaceNearest(void);

void BtlPlaceUnits(Owner *owner) {
    Point points[8];
    Point corners[4];
    Part *part;
    s32 count = 0;
    Point *p = points;
    for (part = owner->model->next->child; part != 0 && count < 8; part = part->next) {
        p->x = part->x;
        p->z = part->z;
        p++;
        count++;
    }
    for (part = owner->model->child; part != 0 && count < 8; part = part->next) {
        p->x = part->x;
        p->z = part->z;
        p++;
        count++;
    }
    for (; count < 8; count++) {
        p->x = 0;
        p->z = 0;
        p++;
    }
    {
        Point *corner = corners;
        for (part = owner->model->next->next->child; part != 0; part = part->next) {
            corner->x = part->x;
            corner->z = part->z;
            corner++;
        }
    }
    BtlPartyCreate(points);
    BtlEnemiesCreate(points);
    BtlUnitsFaceNearest();
}
