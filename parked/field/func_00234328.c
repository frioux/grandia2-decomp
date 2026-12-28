/* score 165 - near miss, s0 and s1 swapped */
#include "common.h"

typedef struct  {
    s32 unk0;
    u8 pad4[0x40];
} S1020BC;
extern void func_00207828(s32, s32);

S1020BC *func_00234328(s32 arg0) {
    S1020BC *table = **((S1020BC ***) 0x1020BC);
    s32 n = **((s32 **) 0x1020C0);
    s32 i;
    S1020BC *e = table;
    for (i = 0; i < n; i++, e++) {
        if (e->unk0 == arg0) {
            return e;
        }
    }
    func_00207828(0xA0002, 0);
    for (i = 0, e = table; i < n; i++, e++) {
        if (e->unk0 == 0x1000) {
            return e;
        }
    }
    return 0;
}
