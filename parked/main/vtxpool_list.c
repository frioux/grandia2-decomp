/* levers best, score 340. */
#include "common.h"

typedef struct  {
    s32 pos;
    s32 size;
    s32 flags;
    s32 used;
} B;
extern B sysHeapNodes[];
extern s32 thHeapUsedCount;
extern s32 thHeapFindFit();
extern void scePrintf();
extern char D_003FDD18[];
extern char D_003FDD58[];
extern char D_003FDD78[];
extern char D_003FDDA0[];

s32 vtxpool_list(s32 size) {
    s32 total;
    B *found;
    B *unused;
    s32 index;
    s32 old;
    s32 rest;
    index = thHeapFindFit(size, &total, &found, &unused, rest);
    if (found == 0) {
        scePrintf(D_003FDD18, total, size);
        return 0;
    }
    old = found->size;
    if (old != size) {
        if ((old != 0x200) && (unused != 0)) {
            if (size < 0x200) {
                found->used = 0x200 - size;
                found->size = 0x200;
                rest = old - 0x200;
                found->flags |= 4;
            } else {
                found->size = size;
                rest = old - size;
                found->used = 0;
                found->flags &= ~4;
            }
            if (rest >= 0x200) {
                unused->pos = found->pos + found->size;
                unused->size = rest;
                unused->flags = 2;
                unused->used = 0;
            } else {
                found->size += rest;
                found->used += rest;
                if (found->used != 0) {
                    found->flags |= 4;
                }
                if (rest < 0) {
                    scePrintf(D_003FDD58, rest, unused, found);
                    scePrintf(D_003FDD78, old, size, found->pos, found->size, found->used, found->flags, unused->size, unused->used, unused->flags);
                }
            }
        } else {
            found->flags |= 4;
            found->used = found->size - size;
        }
    } else {
        found->used = 0;
        found->flags &= ~4;
    }
    found->flags |= 1;
    thHeapUsedCount++;
    if (found->pos >= ((s32) sysHeapNodes)) {
        scePrintf(D_003FDDA0, index);
    }
    return index;
}
