#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} Model1CCAD0;

typedef struct {
    u8 pad0[0x24];
    Model1CCAD0 *model;
} Obj1CCAD0;

extern Obj1CCAD0 *PartyMemberGet(s32 index);
extern f32 D_00246C88[3];

f32 *PartyLeaderGetPosition(void) {
    Model1CCAD0 *m = PartyMemberGet(0)->model;

    D_00246C88[0] = m->pos[0];
    D_00246C88[1] = m->pos[1];
    D_00246C88[2] = m->pos[2];
    return D_00246C88;
}
