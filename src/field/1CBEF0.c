#include "common.h"

typedef struct {
    u8 pad0[0x24];
    void *model;
} Obj1CBEF0;

typedef struct {
    u16 unk0;
    s16 count;
} List1CBEF0;

extern Obj1CBEF0 *PartyMemberGet(s32 index);
extern Obj1CBEF0 *PartyGetMemberById(s32 id);
extern void ChrMotUpdate(void *model);

void PartyCalcPass(List1CBEF0 *list) {
    s32 n = list->count;
    s32 i;

    for (i = 0; i < n; i++) {
        Obj1CBEF0 *o = PartyMemberGet(i);
        if (o == 0) {
            break;
        }
        ChrMotUpdate(o->model);
    }
    ChrMotUpdate(PartyGetMemberById(9)->model);
    ChrMotUpdate(PartyGetMemberById(8)->model);
}
