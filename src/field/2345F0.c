#include "common.h"

typedef struct S2345F0 {
    u16 flags;
    u8 pad2[2];
    s32 state;
    struct S2345F0 *link;
    u8 padC[0x24];
    struct S2345F0 *child;
    struct S2345F0 *next;
    u16 type;
} S2345F0;

extern void func_00234540(S2345F0 *, s32);

void func_002345F0(S2345F0 *node, s32 arg1) {
top:
    if (!(node->flags & 0x1000) && node->type != 6) {
        if (!(node->state & 8)) {
            func_00234540(node->link, arg1);
        }
    } else {
        if (node->state & 8) {
            return;
        }
        node = node->link;
        goto top;
    }
    if (!(node->state & 0x10) && node->child != 0) {
        func_002345F0(node->child, arg1);
    }
    if (node->next != 0) {
        func_002345F0(node->next, arg1);
    }
}

typedef struct {
    s32 unk0;
    u8 pad4[0x3C];
    u16 refs;
} S234328Tex;

typedef struct {
    u8 pad0[8];
    S234328Tex *tex;
} S234278Entry;

typedef struct {
    S234278Entry *entries;
    s32 count;
} S234278;

typedef struct {
    u8 pad0[0x2C];
    void *tree;
    u8 pad30[0x34];
    S234278 *set;
} S2346A8;

extern S234328Tex *func_00234328(s32);
void func_002345F0(S2345F0 *, s32);

s32 func_002346A8(S2346A8 *obj, s32 oldId, s32 newId) {
    S234278 *set;
    S234278Entry *entry;
    S234328Tex *oldTex;
    S234328Tex *newTex;
    s32 i;

    if (obj != 0) {
        set = obj->set;
        oldTex = func_00234328(oldId);
        if (oldTex == 0) {
            return 0;
        }
        for (i = 0; i < set->count; i++) {
            entry = &set->entries[i];
            if (entry->tex == oldTex) {
                newTex = func_00234328(newId);
                if (newTex == 0) {
                    return 0;
                }
                entry->tex = newTex;
                if (oldTex->refs != 0) {
                    oldTex->refs--;
                }
                newTex->refs++;
                func_002345F0((S2345F0 *)obj->tree, i);
                return 1;
            }
        }
    }
    return 0;
}
