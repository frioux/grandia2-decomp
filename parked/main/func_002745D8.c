#include "common.h"

typedef struct {
    s32 unk0[2];
    s32 value;
} I;
typedef struct {
    I *items;
    u32 count;
} L;
extern L *D_002E6D18;

s32 func_002745D8(u32 n) {
    if (D_002E6D18 != 0 && n < D_002E6D18->count) {
        return D_002E6D18->items[n].value;
    }
    return 0;
}
