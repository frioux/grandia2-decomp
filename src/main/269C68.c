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
