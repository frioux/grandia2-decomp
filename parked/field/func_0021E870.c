/* score 180 */
#include "common.h"

typedef struct OccCondTerm {
    s16 type;
    s16 id;
    s16 value;
} OccCondTerm;

typedef struct OccCond {
    u16 op;
    OccCondTerm terms[2];
} OccCond;

typedef struct OccsCmd {
    s16 op;
    s16 arg;
} OccsCmd;
typedef struct OccsEntry {
    s8 state;
    s8 idx;
    s16 id;
    s16 timer;
    u16 flags;
    s16 areaId;
    OccCond cond;
    OccsCmd cmds[32];
} OccsEntry;

typedef struct OccsTable {
    s32 count;
    OccsEntry *items;
} OccsTable;
extern OccsTable *D_0023B140;
OccsEntry *func_0021E870(s32 id) {
    s32 n;
    s32 i;
    OccsEntry *e;

    n = D_0023B140->count;
    for (i = 0; i < n; i++) {
        e = &D_0023B140->items[i];
        if (e->id == id) return e;
    }
    return ((void *)0);
}
