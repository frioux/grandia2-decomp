#include "common.h"

extern s32 MdlPoolSelect(s32 *);
extern s32 func_00209718();
extern s32 D_0023A1F0;
typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x18];
} Entry;

typedef struct {
    s32 count;
    Entry entries[1];
} Table;

extern Table *D_002471A8;

void func_001F3B18(void) {
    MdlPoolSelect(&D_0023A1F0);
    func_00209718();
    D_002471A8->count = 0;
}

void func_001F3B50(s32 arg0) {
    D_002471A8->count = arg0;
}


void *func_001F3B60(s16 id) {
    s32 i;

    if (id < 0) {
        return 0;
    }
    for (i = 0; i < D_002471A8->count; i++) {
        if (D_002471A8->entries[i].id == id) {
            return &D_002471A8->entries[i];
        }
    }
    return 0;
}
