#include "common.h"

typedef struct {
    u32 unk0;
    u32 unk4;
} E;
extern E thTexManEntries[];
extern u32 thTexManCount;

E *thTexMan_Find(u32 key) {
    u32 used = 0;
    s32 i;
    E *e = thTexManEntries;

    for (i = 0; i < 0x12C; i++, e++) {
        if (e->unk0 == key) {
            return e;
        }
        if (e->unk0 != 0xFFFFFFFF) {
            used++;
        }
        if (thTexManCount < used) {
            break;
        }
    }
    return 0;
}
