#include "common.h"

typedef struct {
    u32 id;
    u8 pad[0x30];
    s32 unk34;
    u8 pad2[0x44 - 0x38];
} E;
extern E *njTexMemList;
extern u32 njTexMemCount;

s32 thTexMemListDelete(u32 id) {
    E *e = njTexMemList;
    E *found;
    u32 i;
    E **slot;

    for (i = 0; i < njTexMemCount; i++, e++) {
 /* needed to match */
        if (e->id == id) {
            found = e;
            (*(slot = &found))->id = -1;
            found->unk34 = 0;
            return 1;
        }
    }
    return 0;
}
