/* Parked: score 500. One register short of the disc, the pointer into a line is not kept over the call. */
#include "common.h"

typedef struct Node0012ABE0 Node0012ABE0;
struct Node0012ABE0 {
    u8 pad0[8];
    f32 x;
    u8 padC[4];
    f32 z;
    u8 pad14[4];
    s32 colour;
    u8 pad1C[4];
    f32 width;
    u8 pad24[4];
    f32 depth;
    Node0012ABE0 *child;
    Node0012ABE0 *next;
};
typedef struct  {
    f32 x0;
    f32 z0;
    f32 x1;
    f32 z1;
} Box0012ABE0;
typedef struct  {
    s32 unk0;
    s32 colour;
    f32 x0;
    f32 z0;
    f32 x1;
    f32 z1;
    f32 x;
    f32 z;
} Part0012ABE0;
typedef struct  {
    u8 pad0[0xC];
    Part0012ABE0 part;
} Line0012ABE0;
typedef struct  {
    s32 unk0;
    Node0012ABE0 *below;
    Node0012ABE0 *above;
    u8 padC[0x10];
    s32 belowCount;
    Box0012ABE0 *belowBoxes;
    s32 lineCount;
    Line0012ABE0 *lines;
    s32 boxCount;
    Box0012ABE0 *boxes;
} Ground0012ABE0;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Corner0012ABE0;
extern Ground0012ABE0 D_16D8E8;
extern void *func_0010F410();
extern void func_0010D470();
extern void func_0012A910(Node0012ABE0 *, Line0012ABE0 *);

void func_0012ABE0(void) {
    Node0012ABE0 *node;
    Box0012ABE0 *box;
    Line0012ABE0 *line;
    s32 count;
    s32 i;
    s32 j;
    Part0012ABE0 *part;
    Corner0012ABE0 low0;
    Corner0012ABE0 high0;
    Corner0012ABE0 low1;
    Corner0012ABE0 high1;
    Corner0012ABE0 low2;
    Corner0012ABE0 high2;
    count = 0;
    for (node = D_16D8E8.below->child; node != ((void *) 0); node = node->next) {
        count++;
    }
    D_16D8E8.belowCount = count;
    D_16D8E8.belowBoxes = func_0010F410(count * (sizeof(Box0012ABE0)), node);
    count = 0;
    for (node = D_16D8E8.above->child->child; node != ((void *) 0); node = node->next) {
        count++;
    }
    D_16D8E8.lineCount = count;
    if (count > 0) {
        D_16D8E8.lines = func_0010F410(count * (sizeof(Line0012ABE0)));
    }
    count = 0;
    for (node = D_16D8E8.above->child->next->child; node != ((void *) 0); node = node->next) {
        count++;
    }
    D_16D8E8.boxCount = count;
    if (count > 0) {
        D_16D8E8.boxes = func_0010F410(count * (sizeof(Box0012ABE0)));
    }
    node = D_16D8E8.below->child;
    box = D_16D8E8.belowBoxes;
    for (i = 0; i < D_16D8E8.belowCount; i++, node = node->next, box++) {
        func_0010D470(node, &low0, &high0);
        box->x0 = low0.x + node->x;
        box->z0 = low0.z + node->z;
        box->x1 = high0.x + node->x;
        box->z1 = high0.z + node->z;
    }
    if (D_16D8E8.lineCount > 0) {
        line = D_16D8E8.lines;
        for (j = 0, node = D_16D8E8.above->child->child; (node != ((void *) 0)) && (j < D_16D8E8.lineCount); node = node->next) {
            func_0010D470(node, &low1, &high1, i);
            j++;
            line->part.colour = node->colour;
            line->part.x0 = low1.x * node->width;
            line->part.z0 = low1.z * node->depth;
            line->part.x1 = high1.x * node->width;
            line->part.z1 = high1.z * node->depth;
            line->part.x = node->x;
            line->part.z = node->z;
            func_0012A910(node, line);
            line++;
        }
    }
    if (D_16D8E8.boxCount > 0) {
        node = D_16D8E8.above->child->next->child;
        box = D_16D8E8.boxes;
        for (i = 0; i < D_16D8E8.boxCount; i++, node = node->next, box++) {
            func_0010D470(node, &low2, &high2);
            box->x0 = low2.x + node->x;
            box->z0 = low2.z + node->z;
            box->x1 = high2.x + node->x;
            box->z1 = high2.z + node->z;
        }
    }
}
