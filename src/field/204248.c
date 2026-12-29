#include "common.h"
#include "slots.h"

/* the map's entry points (docs/map-loading.md) */
typedef struct {
    u16 id;
    u8 pad2[0x2A];
} EntryPoint;

typedef struct {
    u32 count;
    EntryPoint *entries;
} EntryTable;

extern EntryTable *mapEntrances;
extern u8 *D_002395B4;
extern s32 D_00247388;
extern void McCallbacksInit(void);

s32 MapEntranceGet(s32 index) {
    if (index < 0 || index >= (s32) mapEntrances->count) {
        return 0;
    }
    return (s32) mapEntrances->entries + index * 0x2C;
}

EntryPoint *MapEntranceFindById(u16 id) {
    EntryTable *table = mapEntrances;
    u32 count = table->count;
    EntryPoint *entry = table->entries;
    u32 i;

    for (i = 0; i < count; i++, entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    if (mapEntrances->count != 0) {
        return mapEntrances->entries;
    }
    return NULL;
}

void func_002042E0(void) {
    (*(s32 (**)(u8 *, s32, s32)) memsetSlot)(D_002395B4, 0, 0xB8);
    D_00247388 = (*(s32 (**)(s32, s32, s32, void (*)(void))) func_002530E0Slot)(0x7A, 0xFF, 0, McCallbacksInit);
}
