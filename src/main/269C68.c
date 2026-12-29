#include "draw_heap.h"

s32 thHeapFindBlockBefore(u32 a) {
    s32 i;

    for (i = 0; i < 0x578; i++) {
        if ((sysHeapNodes[i].kind & 2) && (u32)sysHeapNodes[i].data + sysHeapNodes[i].size == a) {
            return i;
        }
    }
    return -1;
}

s32 thHeapFindFit(s32 size, s32 *total, HeapNode **best, HeapNode **empty) {
    s32 i;
    HeapNode *fit = 0;
    HeapNode *first = 0;
    s32 found = -1;
    s32 sum = 0;
    HeapNode *node;

    if (size < 0x200) {
        size = 0x200;
    }
    for (i = 0, node = sysHeapNodes; i < 0x578; i++, node++) {
        if (node->kind & 2) {
            if (!(node->kind & 1)) {
                sum += node->size;
                if (node->size >= size) {
                    if (!fit) {
                        fit = node;
                        found = i;
                        if (node->size == size) {
                            break;
                        }
                    } else if (node->size == size) {
                        fit = node;
                        found = i;
                        break;
                    } else if (node->size < fit->size) {
                        fit = node;
                        found = i;
                    }
                }
            } else if (node->kind & 4) {
                sum += node->extra;
            }
        } else if (!first) {
            first = node;
        }
    }
    *best = fit;
    *total = sum;
    *empty = first;
    return found;
}

extern s32 thHeapUsedCount;
extern void scePrintf();
extern char D_003FDD18[];
extern char D_003FDD58[];
extern char D_003FDD78[];
extern char D_003FDDA0[];

s32 vtxpool_list(s32 size) {
    s32 total;
    HeapNode *found;
    HeapNode *unused;
    s32 index;
    s32 old;
    s32 rest;
    index = thHeapFindFit(size, &total, &found, &unused);
    if (found == 0) {
        scePrintf(D_003FDD18, total, size);
        return 0;
    }
    old = found->size;
    if (old != size) {
        if ((old != 0x200) && (unused != 0)) {
            if (size < 0x200) {
                found->extra = 0x200 - size;
                found->size = 0x200;
                rest = old - 0x200;
                found->kind |= 4;
            } else {
                found->size = size;
                rest = old - size;
                found->extra = 0;
                found->kind &= ~4;
            }
            if (rest >= 0x200) {
                unused->data = found->data + found->size;
                unused->size = rest;
                unused->kind = 2;
                unused->extra = 0;
            } else {
                found->size += rest;
                found->extra += rest;
                if (found->extra != 0) {
                    found->kind |= 4;
                }
                if (rest < 0) {
                    scePrintf(D_003FDD58, rest, unused, found);
                    scePrintf(D_003FDD78, old, size, found->data, found->size, found->extra, found->kind, unused->size, unused->extra, unused->kind);
                }
            }
        } else {
            found->kind |= 4;
            found->extra = found->size - size;
        }
    } else {
        found->extra = 0;
        found->kind &= ~4;
    }
    found->kind |= 1;
    thHeapUsedCount++;
    if ((s32) found->data >= (s32) sysHeapNodes) {
        scePrintf(D_003FDDA0, index, thHeapUsedCount, found->data, sysHeapNodes);
    }
    return index;
}
