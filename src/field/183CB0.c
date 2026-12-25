#include "common.h"
#include "field_debug.h"

typedef struct {
    char *name;
    s32 value;
} Entry;

typedef struct {
    s32 count;
    Entry entry[1];
} List;

extern List D_0023A440;

void DebugMem2Page(void) {
    s32 i;
    s32 count;
    Entry *e;

    DebugPuts(0xA0002, STR_0023DA98);
    count = D_0023A440.count;
    e = D_0023A440.entry;
    for (i = 0; i < count && e->name != 0; i++, e++) {
        DebugPrintf((i + 5) | 0x20000, STR_0023DAA0, e->name);
        DebugPrintf((i + 5) | 0x110000, STR_0023DAB0, e->value);
    }
}
