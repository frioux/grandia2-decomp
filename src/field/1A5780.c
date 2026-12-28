#include "common.h"

typedef struct {
    u8 pad0[0x4D];
    s8 kind[6];
    s8 value[6];
    u8 pad59[0x13];
} Member;

extern Member *D_0023A360;

void MenuDrawSetSkill(s32 kind, s32 value, s32 row);

void MenuDrawMemberSets(s32 member, s32 row, s32 count) {
    s32 i;
    s32 n;
    Member *m = &D_0023A360[member];

    /* the two arms are the same and emit nothing; the disc's registers need
     * them (found by the permuter) */
    if (member) {
        n = count;
    } else {
        n = count;
    }
    for (i = 0; i < n; i++) {
        Member *p = m;
        MenuDrawSetSkill(m->kind[i], p->value[i], row++);
    }
}
