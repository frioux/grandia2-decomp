#include "common.h"
#include "field_member.h"


void MenuDrawSetSkill(s32 item, s32 index, s32 row);

/* draws the set skills a member has put into their first `count` slots */
void MenuDrawMemberSets(s32 member, s32 row, s32 count) {
    s32 i;
    s32 n;
    SaveMember *m = &gMembers[member];

    /* the two arms are the same and emit nothing; the disc's registers need
     * them (found by the permuter) */
    if (member) {
        n = count;
    } else {
        n = count;
    }
    for (i = 0; i < n; i++) {
        SaveMember *p = m;
        MenuDrawSetSkill(m->skillItem[i], p->skillNo[i], row++);
    }
}
