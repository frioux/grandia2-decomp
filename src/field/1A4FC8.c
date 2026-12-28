#include "common.h"

extern void MenuDrawSlotEntry(s32, s32, s32, s32);

void MenuDrawSlotColumn(s32 id, s32 member, s32 line, s32 other) {
    s32 i;

    for (i = 0; i < 6; i++) {
        MenuDrawSlotEntry(id, i + member * 6, line + i, other);
    }
}
