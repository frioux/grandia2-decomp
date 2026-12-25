#include "common.h"

typedef struct {
    u32 id;
    u8 pad[0x30];
    s32 unk34;
    u8 pad2[0x44 - 0x38];
} E;
extern E *D_002E6D1C;
extern u32 D_002E6D20;

s32 func_00272B10(u32 id) {
    E *e = D_002E6D1C;
    E *found;
    u32 i;
    E **slot;

    for (i = 0; i < D_002E6D20; i++, e++) {
        if (1) { /* needed to match */
        }
        if (e->id == id) {
            found = e;
            (*(slot = &found))->id = -1;
            found->unk34 = 0;
            return 1;
        }
    }
    return 0;
}
