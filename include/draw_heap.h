#ifndef DRAW_HEAP_H
#define DRAW_HEAP_H

#include "common.h"

/* The blocks of the drawing code's own heap, 0x578 descriptors. */
typedef struct {
    char *data; /* address of the block */
    s32 size;
    u32 kind;  /* 1: in use, 2: descriptor in use, 4: can be given back */
    s32 extra; /* bytes that could be given back */
} HeapNode;

extern HeapNode sysHeapNodes[0x578];

#endif
