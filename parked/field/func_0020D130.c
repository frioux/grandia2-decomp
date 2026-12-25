#include "common.h"

typedef struct {
    s8 kind;
    s8 used;
    u8 pad2;
    s8 count;
    u8 pad4[0x18];
} Entry;

typedef struct {
    u8 pad0[2];
    u16 count;
    s32 members[4];
} Party;

typedef struct {
    u8 pad0[2];
    s16 id;
} Member;

extern Entry D_00248580[];
extern Party D_00239840;
extern s32 func_001CBB58(void);
extern Member *func_001CEE38(s32);
extern s32 func_0020BB40(s32);

/* takes the party member `id` out of the list */
s32 func_0020D130(s32 id) {
    s32 index = func_0020BB40(id);

    if (index != -1) {
        s32 count;
        s32 i;

//{
        D_00248580[index].count = 0;
//|
        Entry *entry = &D_00248580[index];

        entry->count = 0;
//}
        count = func_001CBB58();
        for (i = 0; i < count; i++) {
            Member *member = func_001CEE38(i);

            if (member == 0) {
                break;
            }
            if (member->id == id) {
                s32 j;

                for (j = i; j < count - 1; j++) {
                    D_00239840.members[j] = D_00239840.members[j + 1];
                }
                D_00239840.members[count - 1] = 0;
                D_00239840.count--;
            }
        }
    }
    return 0;
}
