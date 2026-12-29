/* The renderer: its heap and strip and model caches. */
#include "common.h"
#include "draw_heap.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} HeapBlock;

typedef struct Node {
    u8 unk0[0x18];
    u32 flags;
    u8 unk1C[0x8];
    s32 unk24;
    u8 unk28[0x4];
    struct Node *next;
    u8 unk30[0x4];
} Node;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 flags;
    s32 unk10;
    s32 age;
} E;

extern s32 thCurrentScreenPacket;
extern s32 thPolygonEntryCount;
extern s32 thOpaquePolygonCount;
extern s32 thTransPolygonCount;
extern s32 thFrontPolygonCount;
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
extern u8 thPolyPool[];
extern u8 *thPolyPoolPtr;
extern s32 thHeapUsedCount;
extern void scePrintf(const char *, ...);
extern char D_003FDD18[];
extern char D_003FDD58[];
extern char D_003FDD78[];
extern char D_003FDDA0[];
extern void thHeapNodeClear(HeapNode *);
extern Node thStripNodes[];
extern s32 thStripNodeCount;
extern Node *thStripNodeFreeHint;
extern s32 thStripNodeOverflow;
extern char D_003FDDC8[];
extern char D_003FDE08[];
extern void thStripNodeClear(void *);
extern void thModelCacheClear(void *);
extern s32 thModelCacheCount;
extern E thModelCache[500];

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

s32 thHeapFindBlockAt(u32 a) {
    HeapBlock *e = sysHeapNodes;
    s32 i;

    for (i = 0; i < 0x578; i++, e++) {
        if ((e->unk8 & 2) && e->unk0 == a) {
            return i;
        }
    }
    return -1;
}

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
        other = thHeapFindBlockBefore((u32) block->data);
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

Node *entry_strip_header(Node *tail) {
    Node *node = thStripNodes;
    Node *end = thStripNodes + 0x708;
    Node *spare;
    spare = thStripNodeFreeHint;
    thStripNodeFreeHint = 0;
    if (tail != 0) {
        while (tail->next != 0) {
            tail = tail->next;
        }
    }
    if (thStripNodeCount >= 0x708) {
        scePrintf(D_003FDDC8, thStripNodeCount, thStripNodeOverflow);
        thStripNodeOverflow++;
        return node;
    }
    thStripNodeCount++;
    if (spare != 0) {
        spare->flags = 1;
        spare->unk24 = -1;
        spare->next = 0;
        if (tail != 0) {
            tail->next = spare;
        }
        return spare;
    }
    for (; node < end; node++) {
        if (!(node->flags & 1)) {
            if (spare == 0) {
                node->flags = 1;
                node->next = 0;
                node->unk24 = -1;
                if (tail != 0) {
                    tail->next = node;
                }
                spare = node;
            } else {
                thStripNodeFreeHint = node;
                return spare;
            }
        }
    }
    if (spare != 0) {
        return spare;
    }
    scePrintf(D_003FDE08, thStripNodeCount);
    return tail;
}

void thStripNodeFree(void *arg0) {
    s32 temp_a0;
    void *temp_a0_2;

    temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x24));
    if (temp_a0 != -1) {
        thHeapFree(temp_a0);
    }
    temp_a0_2 = (*(void **)((u8 *)(arg0) + 0x2C));
    if (temp_a0_2 != 0) {
        thStripNodeFree(temp_a0_2);
    }
    thStripNodeClear(arg0);
    thStripNodeFreeHint = arg0;
    thStripNodeCount -= 1;
}

void thModelCacheFree(void *arg0) {
    s32 temp_a0;

    temp_a0 = (*(s32 *)((u8 *)(arg0) + 8));
    if (temp_a0 != 0) {
        thStripNodeFree(temp_a0);
    }
    thModelCacheClear(arg0);
    thModelCacheCount -= 1;
}

void thModelCacheUpdate(void) {
    E *e = thModelCache;
    s32 i;

    for (i = 499; i >= 0; i--, e++) {
        if (e->flags & 1) {
            if (e->flags & 2) {
                if (e->flags & 0x20) {
                    thModelCacheFree(e);
                }
            } else {
                if (++e->age >= 3) {
                    thModelCacheFree(e);
                }
            }
            e->unk10 = 0;
            e->flags &= ~6;
        }
    }
}
