/* score 145 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    s32 unk0;
    u8 pad4[0x40];
} S1020BC;

inline s32 inline_fn(s32 **arg0) {
    return *(*arg0);
}

S1020BC *func_002343D8(s32 arg0) {
    S1020BC *e = *((S1020BC **) 0x1020BC);
    s32 new_var;
    s32 n = inline_fn((s32 **) 0x1020C0);
    s32 i;
    new_var = n;
    for (i = 0; i < new_var; i++, e++) {
        if (e->unk0 == arg0) {
            return e;
        }
    }
    new_var = 0;
    return new_var;
}
