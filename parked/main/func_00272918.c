/* permuter best, score 155 (it may carry permuter constructs). */
#include "common.h"

typedef struct  {
    u32 gbix;
    u8 pad4[0x30];
    s32 unk34;
    u8 pad38[0xC];
} Slot;
extern Slot *D_002E6D1C;
extern u32 D_002E6D20;
extern u32 D_002E6E34;
extern char D_003FE458[];
extern void func_002A6A80(const char *);

Slot *func_00272918(u32 gbix) {
    u32 i;
    Slot *s;
    u32 new_var;
    if (D_002E6D1C == 0) {
        return 0;
    }
    for (i = 0, s = D_002E6D1C; i < D_002E6D20; i++, s++) {
        if (s->gbix == new_var) {
            if (new_var == (-1)) {
                s->gbix = D_002E6E34--;
                s->unk34 = 0;
            }
            return s;
        }
    }
    for (i = 0, s = D_002E6D1C; i < D_002E6D20; i++, s++) {
        if ((-1) == (new_var = s->gbix)) {
            s->gbix = new_var;
            s->unk34 = 0;
            return s;
        }
    }
    func_002A6A80(D_003FE458);
    return 0;
}
