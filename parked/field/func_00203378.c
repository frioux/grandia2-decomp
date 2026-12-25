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

extern Node *func_001DB8D8(void);
extern void func_001DB830(Node *);

//{
void func_00203378(PointRecord *record, s32 count) {
    while (count > 0) {
//|
void func_00203378(PointRecord *record, s32 count) {
    for (; count > 0;) {
//|
void func_00203378(PointRecord *points, s32 total) {
    PointRecord *record = points;
    s32 count = total;

    while (count > 0) {
//|
void func_00203378(PointRecord *record, s32 count) {
    s32 i;

    for (i = count; i > 0;) {
//}
        Node *node = func_001DB8D8();
        Position *position = (Position *) &node->x;

//{
        count--;
//|
        i--;
//}
        node->kind = 2;
        position->z = record->z;
        node->x = record->x;
        position->pad4 = 0;
        position->y = record->y;
        record++;
        func_001DB830(node);
    }
}
