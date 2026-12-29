#include "common.h"

typedef struct  {
    s32 unk0;
    u8 pad4[0x40];
} S1020BC;
extern void NoteLogAdd(s32, s32);

S1020BC *TexEntryFindOrFree(s32 arg0) {
    s32 n = *(*((s32 **) 0x1020C0));
    s32 i;
    S1020BC *table = *(*((S1020BC ***) 0x1020BC));
    S1020BC *e = table;
    for (i = 0; i < n; i++, e++) {
        if (e->unk0 == arg0) {
            return e;
        }
    }
    e = table;
    NoteLogAdd(0xA0002, 0);
    for (i = 0; i < n; i++, e++) {
        if (e->unk0 == 0x1000) {
            return e;
        }
    }
    return 0;
}
