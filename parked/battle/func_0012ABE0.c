/* Parked: score 1052. One register short of the disc, the pointer into a line is not kept over the call. */
#include "common.h"

typedef struct Node0012ABE0 Node0012ABE0;
struct Node0012ABE0 {
    u8 pad0[8];
    f32 x;                  /* +0x8 */
    u8 padC[4];
    f32 z;                  /* +0x10 */
    u8 pad14[4];
    s32 colour;             /* +0x18 */
    u8 pad1C[4];
    f32 width;              /* +0x20 */
    u8 pad24[4];
    f32 depth;              /* +0x28 */
    Node0012ABE0 *child;    /* +0x2C */
    Node0012ABE0 *next;     /* +0x30 */
};

typedef struct {
    f32 x0, z0, x1, z1;
} Box0012ABE0;

typedef struct {
    s32 unk0;
    s32 colour;             /* +0x4 */
    f32 x0, z0, x1, z1;     /* +0x8 */
    f32 x, z;               /* +0x18 */
} Part0012ABE0;

typedef struct {
    u8 pad0[0xC];
    Part0012ABE0 part;      /* +0xC */
} Line0012ABE0;

typedef struct {
    s32 unk0;
    Node0012ABE0 *below;    /* +0x4 */
    Node0012ABE0 *above;    /* +0x8 */
    u8 padC[0x10];
    s32 belowCount;         /* +0x1C */
    Box0012ABE0 *belowBoxes;/* +0x20 */
    s32 lineCount;          /* +0x24 */
    Line0012ABE0 *lines;    /* +0x28 */
    s32 boxCount;           /* +0x2C */
    Box0012ABE0 *boxes;     /* +0x30 */
} Ground0012ABE0;

typedef struct {
    f32 x, y, z, w;
} Corner0012ABE0;

extern Ground0012ABE0 D_16D8E8;
extern void *func_0010F410(s32);
extern void func_0010D470(Node0012ABE0 *, Corner0012ABE0 *, Corner0012ABE0 *);
extern void func_0012A910(Node0012ABE0 *, Line0012ABE0 *);

/* Makes the boxes and lines the ground checks use, from the map's nodes. */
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
    for (node = D_16D8E8.below->child; node != NULL; node = node->next) {
        count++;
    }
    D_16D8E8.belowCount = count;
    D_16D8E8.belowBoxes = func_0010F410(count * sizeof(Box0012ABE0));
    count = 0;
    for (node = D_16D8E8.above->child->child; node != NULL; node = node->next) {
        count++;
    }
    D_16D8E8.lineCount = count;
    if (count > 0) {
        D_16D8E8.lines = func_0010F410(count * sizeof(Line0012ABE0));
    }
    count = 0;
    for (node = D_16D8E8.above->child->next->child; node != NULL; node = node->next) {
        count++;
    }
    D_16D8E8.boxCount = count;
    if (count > 0) {
        D_16D8E8.boxes = func_0010F410(count * sizeof(Box0012ABE0));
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
        for (j = 0, node = D_16D8E8.above->child->child; node != NULL && j < D_16D8E8.lineCount; node = node->next) {
            func_0010D470(node, &low1, &high1);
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
