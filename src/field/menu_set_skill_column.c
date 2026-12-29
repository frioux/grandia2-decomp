/*
 * Drawing a column of set skills (alone: built without the first scheduling
 * pass).
 */
#pragma nosched

#include "common.h"

void MenuDrawSetSkill(s32 item, s32 index, s32 line);

/* draws six of the skills of an item's book, the `group`th six, from line `first` on */
void MenuDrawSetSkillColumn(s32 item, s32 group, s32 first) {
    s32 i;

    for (i = 0; i < 6; i++) {
        MenuDrawSetSkill(item, i + group * 6, first++);
    }
}
