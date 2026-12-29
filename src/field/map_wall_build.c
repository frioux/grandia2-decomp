/* Building the map's extra walls; its own file for the pragma. */
#pragma cc 991111-01
#include "common.h"
#include "slots.h"
#include "field_mapwall.h"

typedef struct {
    u16 first;
    u16 last;
} AreaRecord;

typedef struct {
    f32 x;
    f32 z;
} PointXZ;

/* a round wall in the map file */
typedef struct {
    f32 x;
    f32 z;
    f32 radius;
} CircleRecord;

extern MapWall *MapWallAllocChain(s32);
extern void MapWallAdd(MapWall *);
extern void NoteLogAdd(u32, s32);
extern MapWall *MapWallAllocCylinder(void);

/* Makes a node for each area of the map from its range of points, with their
 * middle and the square root of the farthest distance. */
void MapWallBuildChains(AreaRecord *records, PointXZ *points, s32 count) {
    s32 i;
    s32 n;
    for (i = 0; i < count; i++) {
        s32 first = records[i].first;
        s32 length = (records[i].last - first) + 1;
        MapWall *node = MapWallAllocChain(length);
        MapWallChain *area;
        f32 sumZ;
        f32 sumX;
        f32 lastX;
        f32 lastZ;
        f32 radius;
        f32 x;
        f32 z;
        s32 j;
        if (node == ((void *) 0)) {
            NoteLogAdd(0x80001, 0);
            break;
        }
        sumZ = 0.0f;
        node->kind = MAP_WALL_CHAIN;
        area = &node->shape.chain;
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
                NoteLogAdd(0x80000, 0);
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
        area->x = sumX;
        area->z = sumZ;
        area->reach = sqrtf(radius);
        MapWallAdd(node);
    }
}

void MapWallBuildCylinders(CircleRecord *record, s32 count) {
    if (count > 0) {
        CircleRecord *from = record;
        s32 n = count;

        do {
            MapWall *node = MapWallAllocCylinder();
            MapWallCircle *at = &node->shape.circle;

            n--;
            node->kind = MAP_WALL_CIRCLE;
            at->radius = from->radius;
            at->x = from->x;
            at->y = 0;
            at->z = from->z;
            from++;
            MapWallAdd(node);
        } while (n != 0);
    }
}
