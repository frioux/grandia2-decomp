/* score 200 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    s32 unk0;
    u8 pad4[0x40];
} S1020BC;
extern void func_00207828(s32, s32);

S1020BC *func_00234328(s32 arg0) {
    S1020BC *table = *((S1020BC **) 0x1020BC);
    S1020BC *new_var2;
    s32 n = *(*((s32 **) 0x1020C0));
    S1020BC *e;
    s32 new_var;
    s32 i;
    e = table;
    new_var = (i = n);
    for (i = 0; i < new_var; i++, e++) {
        new_var2 = e;
        if (new_var2->unk0 == arg0) {
            return new_var2;
        }
    }
    e = table;
    func_00207828(0xA0002, 0);
    for (i = 0; i < new_var; i++, e++) {
        if (0x1000 == e->unk0) {
            return e;
        }
    }
    return 0;
}
