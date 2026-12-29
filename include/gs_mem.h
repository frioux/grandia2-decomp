/* The GS memory allocator (src/main/gs_mem.c, gs_mem_free.c). */
#ifndef GS_MEM_H
#define GS_MEM_H

#include "common.h"

/* Flags in a block's size. */
#define GS_MEM_PERMANENT 0x80000000
#define GS_MEM_FREE 0x40000000

/* a stretch of GS memory, in a doubly linked list */
typedef struct GsMemBlock {
    struct GsMemBlock *next;
    struct GsMemBlock *prev;
    s32 addr;
    s32 size;
    s32 frames;
} GsMemBlock;

#endif
