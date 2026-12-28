#include "common.h"

typedef struct  {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x38];
} S21F738;
typedef struct  {
    s32 count;
    S21F738 entries[1];
} S24950C;
extern S24950C *D_0024950C;

S21F738 *func_0021F738(s32 arg0) {
    S24950C *t = D_0024950C;
    s32 n = t->count;
    s32 i;

    for (i = 0; i < n; i++) {
        S21F738 *e = &t->entries[i];

        if (e->unk2 == arg0) {
            return e;
        }
    }
    return 0;
}
