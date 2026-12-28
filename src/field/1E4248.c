#include "common.h"

struct OccCond;
struct OccsEntry;
void func_001E4080(s16);
void func_001E4248(s16);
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
    s16 unk2;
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
extern OccsTable *D_00238F68;

void func_001E4248(s16 id) {
    s32 i;
    i = 0;
    while (i < D_00238F68->count) {
        if (((OccsEntry *) ((i * 0x78) + ((u32) D_00238F68->items)))->id == id) {
            func_001E4080(i);
            break;
        }
        i++;
    }
}
