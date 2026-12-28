/* permuter best, score 155 (it may carry permuter constructs). */
#include "common.h"

typedef struct  {
    u32 gbix;
    u8 pad4[0x30];
    s32 unk34;
    u8 pad38[0xC];
} Slot;
extern Slot *njTexMemList;
extern u32 njTexMemCount;
extern u32 D_002E6E34;
extern char D_003FE458[];
extern void scePrintf(const char *);

Slot *func_00272918(u32 gbix) {
    u32 i;
    Slot *s;
    u32 new_var;
    if (njTexMemList == 0) {
        return 0;
    }
    for (i = 0, s = njTexMemList; i < njTexMemCount; i++, s++) {
        if (s->gbix == new_var) {
            if (new_var == (-1)) {
                s->gbix = D_002E6E34--;
                s->unk34 = 0;
            }
            return s;
        }
    }
    for (i = 0, s = njTexMemList; i < njTexMemCount; i++, s++) {
        if ((-1) == (new_var = s->gbix)) {
            s->gbix = new_var;
            s->unk34 = 0;
            return s;
        }
    }
    scePrintf(D_003FE458);
    return 0;
}
