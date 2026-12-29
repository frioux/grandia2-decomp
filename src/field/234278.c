#include "common.h"

typedef struct {
    u8 pad0[0x40];
    u16 refs;
} TexEntry;

typedef struct {
    u8 pad0[8];
    TexEntry *tex;
} TexSlot;

typedef struct {
    TexSlot *slots;
    s32 count;
} TexSet;

typedef struct {
    s32 count;
    s32 ids[1];
} TexIds;

extern TexSet *func_00209FA8(void);
extern TexSlot *func_00209F68(s32);
extern TexEntry *TexEntryFindOrFree(s32);

TexSet *TexListCreate(TexIds *ids) {
    s32 count = ids->count;
    TexSet *set = func_00209FA8();
    TexSlot *slots = func_00209F68(count);
    TexEntry *tex;
    s32 i;
    s32 unused[4];

    set->count = count;
    set->slots = slots;
    for (i = 0; i < count; i++) {
        tex = TexEntryFindOrFree(ids->ids[i]);
        slots[i].tex = tex;
        tex->refs++;
    }
    return set;
}
