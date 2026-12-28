/* score 330 - same size, register allocation and instruction order differ */
#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x40];
} S1020BC;

S1020BC *func_002343D8(s32 arg0) {
    S1020BC *e = *(S1020BC **)0x1020BC;
    s32 n = **(s32 **)0x1020C0;
    s32 i;

    for (i = 0; i < n; i++, e++) {
        if (e->unk0 == arg0) {
            return e;
        }
    }
    return 0;
}
