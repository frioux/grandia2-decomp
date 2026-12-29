#include "common.h"
#pragma cc 991111-01

typedef struct {
    u16 first;
    u16 last;
} AreaRecord;
typedef struct {
    f32 x;
    f32 z;
} PointXZ;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    s32 count;
    f32 centerX;
    f32 centerZ;
    f32 radius;
    Vec points[1];
} Area;
typedef struct {
    s32 kind;
    Area area;
} Node;
extern Node *func_001DB8B0(s32);
extern void MapWallListAdd(Node *);
extern void func_00207828(u32, s32);

/* Makes a node for each area of the map from its range of points, with their
 * middle and the square root of the farthest distance. */
void func_00203138(AreaRecord *records, PointXZ *points, s32 count) {
    s32 i;
    s32 n;
    for (i = 0; i < count; i++) {
        s32 first = records[i].first;
        s32 length = (records[i].last - first) + 1;
        Node *node = func_001DB8B0(length);
        Area *area;
        f32 sumZ;
        f32 sumX;
        f32 lastX;
        f32 lastZ;
        f32 radius;
        f32 x;
        f32 z;
        s32 j;
        if (node == ((void *) 0)) {
            func_00207828(0x80001, 0);
            break;
        }
        sumZ = 0.0f;
        node->kind = 1;
        area = &node->area;
        area->count = length;
        sumX = sumZ;
        lastX = sumZ;
        lastZ = sumZ;
        for (j = 0; j < length; j++) {
            x = points[first + j].x;
            z = points[first + j].z;
            area->points[j].x = x;
            area->points[j].y = 0;
            sumX += x;
            area->points[j].z = z;
            sumZ += z;
            if ((lastX == x) && (lastZ == z)) {
                func_00207828(0x80000, 0);
            }
            lastX = x;
            lastZ = z;
        }
        n = count;
        sumX /= (f32) n;
        sumZ /= (f32) n;
        radius = 0.0f;
        for (j = 0; j < length; j++) {
            f32 distance;
            x = points[first + j].x - sumX;
            z = points[first + j].z - sumZ;
            distance = (x * x) + (z * z);
            if (radius < distance) {
                radius = distance;
            }
        }
        area->centerX = sumX;
        area->centerZ = sumZ;
        area->radius = (*((f32 (**)(f32)) 0x101994))(radius);
        MapWallListAdd(node);
    }
}

/* a point of the map file */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} PointRecord;

/* the other kind of node: one value with a position */
typedef struct {
    f32 x;
    f32 unk4;
    f32 y;
    f32 z;
} Upright;

typedef struct {
    s32 kind;
    Upright at;
} UprightNode;

extern UprightNode *func_001DB8D8(void);

void func_00203378(PointRecord *record, s32 count) {
    if (count > 0) {
        PointRecord *from = record;
        s32 n = count;

        do {
            UprightNode *node = func_001DB8D8();
            Upright *at = &node->at;

            n--;
            node->kind = 2;
            at->z = from->z;
            at->x = from->x;
            at->unk4 = 0;
            at->y = from->y;
            from++;
            MapWallListAdd((Node *)node);
        } while (n != 0);
    }
}
