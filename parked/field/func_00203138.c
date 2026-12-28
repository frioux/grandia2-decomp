#pragma cc 991111-01
/* score 175. */
/* near: gcc puts the first div.s into the delay slot of the branch over it, which
 * the original compiler never does (compile.py then puts its nops in the slot). */
#include "common.h"

typedef struct  {
    u16 first;
    u16 last;
} AreaRecord;
typedef struct  {
    f32 x;
    f32 z;
} PointXZ;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    s32 count;
    f32 centerX;
    f32 centerZ;
    f32 radius;
    Vec points[1];
} Area;
typedef struct  {
    s32 kind;
    Area area;
} Node;
extern Node *func_001DB8B0(s32);
extern void func_001DB830(Node *);
extern void func_00207828(u32, s32);

void func_00203138(AreaRecord *records, PointXZ *points, s32 count) {
    s32 i;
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
        sumZ /= (f32) count;
        area->centerZ = sumZ;
        sumX /= (f32) count;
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
        area->radius = (*((f32 (**)(f32)) 0x101994))(radius);
        func_001DB830(node);
    }
}
