#include "common.h"
#pragma nosched

void MenuDrawSetSkill(s32 arg0, s32 arg1, s32 arg2);

void func_001A5818(s32 arg0, s32 group, s32 first) {
    s32 i;

    for (i = 0; i < 6; i++) {
        MenuDrawSetSkill(arg0, i + group * 6, first++);
    }
}
