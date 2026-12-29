/* The renderer: its heap and strip and model caches. */
#include "draw_heap.h"
#include "th_render.h"

extern s32 thCurrentScreenPacket;
extern s32 thCurrentEasyLightPacket;
extern s32 thCurrentLightPacket;
extern s32 thScreenPacketCount;
extern s32 thEasyLightPacketCount;
extern s32 thLightPacketCount;
extern s32 thLightSetPacketCount;
extern s32 thColorPacketCount;
extern s32 thPolyVtxBufferUsed;
extern s32 thDrawEntryCount;
extern s32 thOpaqueEntryCount;
extern s32 thTransEntryCount;
extern s32 thModifierEntryCount;
extern s32 thPolygonEntryCount;
extern s32 thOpaquePolygonCount;
extern s32 thTransPolygonCount;
extern s32 thFrontPolygonCount;
extern u8 thPolyPool[];
extern u8 *thPolyPoolPtr;
extern s32 thHeapUsedCount;
extern ThStripNode thStripNodes[0x708];
extern s32 thStripNodeCount;
extern ThStripNode *thStripNodeFreeHint;
extern s32 thStripNodeOverflow;
extern s32 thModelCacheCount;
extern ThModelCache thModelCache[500];
extern void thHeapNodeClear(HeapNode *node);
extern void scePrintf(const char *, ...);

/* Start a frame with every per-frame pool empty. */
void thDrawListsReset(void) {
    thCurrentScreenPacket = 0;
    thCurrentEasyLightPacket = 0;
    thCurrentLightPacket = 0;
    thScreenPacketCount = 0;
    thEasyLightPacketCount = 0;
    thLightPacketCount = 0;
    thLightSetPacketCount = 0;
    thColorPacketCount = 0;
    thPolyVtxBufferUsed = 0;
    thDrawEntryCount = 0;
    thOpaqueEntryCount = 0;
    thTransEntryCount = 0;
    thModifierEntryCount = 0;
    thPolygonEntryCount = 0;
    thOpaquePolygonCount = 0;
    thTransPolygonCount = 0;
    thFrontPolygonCount = 0;
    thPolyPoolPtr = thPolyPool;
}

/* The index of the block starting at addr, or -1. */
s32 thHeapFindBlockAt(char *addr) {
    HeapNode *node = sysHeapNodes;
    s32 i;

    for (i = 0; i < 0x578; i++, node++) {
        if ((node->kind & 2) && node->data == addr) {
            return i;
        }
    }
    return -1;
}

/* The index of the block ending at addr, or -1. */
s32 thHeapFindBlockBefore(char *addr) {
    s32 i;

    for (i = 0; i < 0x578; i++) {
        if ((sysHeapNodes[i].kind & 2) && sysHeapNodes[i].data + sysHeapNodes[i].size == addr) {
            return i;
        }
    }
    return -1;
}

/* Pick the smallest free block that holds size bytes; also give the free bytes
 * in all and an unused descriptor. */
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

/* Allocate size bytes from the heap; returns the block's index, or 0. */
s32 vtxpool_list(s32 size) {
    s32 total;
    HeapNode *fit;
    HeapNode *spare;
    s32 index;
    s32 oldSize;
    s32 rest;

    index = thHeapFindFit(size, &total, &fit, &spare);
    if (fit == 0) {
        scePrintf(STR_003FDD18, total, size);
        return 0;
    }
    oldSize = fit->size;
    if (oldSize != size) {
        if ((oldSize != 0x200) && (spare != 0)) {
            if (size < 0x200) {
                fit->extra = 0x200 - size;
                fit->size = 0x200;
                rest = oldSize - 0x200;
                fit->kind |= 4;
            } else {
                fit->size = size;
                rest = oldSize - size;
                fit->extra = 0;
                fit->kind &= ~4;
            }
            if (rest >= 0x200) {
                spare->data = fit->data + fit->size;
                spare->size = rest;
                spare->kind = 2;
                spare->extra = 0;
            } else {
                fit->size += rest;
                fit->extra += rest;
                if (fit->extra != 0) {
                    fit->kind |= 4;
                }
                if (rest < 0) {
                    scePrintf(STR_003FDD58, rest, spare, fit);
                    scePrintf(STR_003FDD78, oldSize, size, fit->data, fit->size, fit->extra, fit->kind, spare->size, spare->extra, spare->kind);
                }
            }
        } else {
            fit->kind |= 4;
            fit->extra = fit->size - size;
        }
    } else {
        fit->extra = 0;
        fit->kind &= ~4;
    }
    fit->kind |= 1;
    thHeapUsedCount++;
    if ((s32) fit->data >= (s32) sysHeapNodes) {
        scePrintf(STR_003FDDA0, index, thHeapUsedCount, fit->data, sysHeapNodes);
    }
    return index;
}

/* Free a block, joining it with its free neighbours. */
void thHeapFree(s32 n) {
    HeapNode *block = &sysHeapNodes[n];
    s32 other;

    block->extra = 0;
    block->kind &= ~5;
    thHeapUsedCount--;
    while (1) {
        other = thHeapFindBlockAt(block->data + block->size);
        if (other != -1 && !(sysHeapNodes[other].kind & 1)) {
            block->size += sysHeapNodes[other].size;
            thHeapNodeClear(&sysHeapNodes[other]);
        } else {
            break;
        }
    }
    while (1) {
        other = thHeapFindBlockBefore(block->data);
        if (other != -1) {
            if (sysHeapNodes[other].kind & 1) {
                if (sysHeapNodes[other].kind & 4) {
                    if (sysHeapNodes[other].size - sysHeapNodes[other].extra >= 0x200) {
                        block->size += sysHeapNodes[other].extra;
                        block->data -= sysHeapNodes[other].extra;
                        sysHeapNodes[other].size -= sysHeapNodes[other].extra;
                        sysHeapNodes[other].extra = 0;
                        sysHeapNodes[other].kind &= ~4;
                    }
                }
                break;
            }
            sysHeapNodes[other].size += block->size;
            thHeapNodeClear(block);
            block = &sysHeapNodes[other];
        } else {
            break;
        }
    }
}

/* Take a strip node and link it to the end of list; returns it. */
ThStripNode *entry_strip_header(ThStripNode *list) {
    ThStripNode *node = thStripNodes;
    ThStripNode *end = thStripNodes + 0x708;
    ThStripNode *found;

    found = thStripNodeFreeHint;
    thStripNodeFreeHint = 0;
    if (list != 0) {
        while (list->next != 0) {
            list = list->next;
        }
    }
    if (thStripNodeCount >= 0x708) {
        scePrintf(STR_003FDDC8, thStripNodeCount, thStripNodeOverflow);
        thStripNodeOverflow++;
        return node;
    }
    thStripNodeCount++;
    if (found != 0) {
        found->flags = 1;
        found->heapBlock = -1;
        found->next = 0;
        if (list != 0) {
            list->next = found;
        }
        return found;
    }
    for (; node < end; node++) {
        if (!(node->flags & 1)) {
            if (found == 0) {
                node->flags = 1;
                node->next = 0;
                node->heapBlock = -1;
                if (list != 0) {
                    list->next = node;
                }
                found = node;
            } else {
                thStripNodeFreeHint = node;
                return found;
            }
        }
    }
    if (found != 0) {
        return found;
    }
    scePrintf(STR_003FDE08, thStripNodeCount);
    return list;
}

/* Free a strip node, its heap block and the nodes after it. */
void thStripNodeFree(ThStripNode *node) {
    if (node->heapBlock != -1) {
        thHeapFree(node->heapBlock);
    }
    if (node->next != 0) {
        thStripNodeFree(node->next);
    }
    thStripNodeClear(node);
    thStripNodeFreeHint = node;
    thStripNodeCount--;
}

/* Free a cache entry and its strips. */
void thModelCacheFree(ThModelCache *cache) {
    if (cache->nodes != 0) {
        thStripNodeFree(cache->nodes);
    }
    thModelCacheClear(cache);
    thModelCacheCount--;
}

/* End of a frame: free the cache entries to rebuild or not drawn for 3 frames. */
void thModelCacheUpdate(void) {
    ThModelCache *cache = thModelCache;
    s32 i;

    for (i = 499; i >= 0; i--, cache++) {
        if (cache->flags & 1) {
            if (cache->flags & 2) {
                if (cache->flags & 0x20) {
                    thModelCacheFree(cache);
                }
            } else {
                if (++cache->age >= 3) {
                    thModelCacheFree(cache);
                }
            }
            cache->draws = 0;
            /* matching quirk: the disc masks with a sign-extended -7 */
            cache->flags = (s32)cache->flags & ~6;
        }
    }
}
