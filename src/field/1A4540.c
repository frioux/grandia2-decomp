#include "common.h"

typedef struct {
    s16 unk0;
    s16 id;
} Member;

typedef struct {
    s16 unk0;
    s16 count;
} Party;

extern s32 D_0023739C; /* entries in the list */
extern s32 D_002373A0[];
extern s32 D_002373C0[];
extern Party D_00239840;

s32 ScriptFlagTest(s32 flag);
s32 ScriptVarRead(s32 kind, s32 index);
Member *func_001CEE38(s32 index);

void MenuBuildPartyOrder(void) {
    s32 i;
    s32 seen;
    Member *member;

    D_0023739C = 0;
    if (ScriptFlagTest(0x8DF)) {
        D_002373A0[D_0023739C] = ScriptVarRead(0, 0x11C) + 6;
        D_002373C0[D_0023739C] = 0;
        D_0023739C++;
        return;
    }
    seen = 0;
    for (i = 0; seen < D_00239840.count; i++) {
        member = func_001CEE38(i);
        if (member != NULL) {
            seen++;
            if (!ScriptFlagTest((u16)(member->id + 0x84F))) {
                D_002373A0[D_0023739C] = member->id - 1;
                if (member->id == 7) {
                    D_002373C0[D_0023739C] = 3;
                } else {
                    D_002373C0[D_0023739C] = member->id - 1;
                }
                D_0023739C++;
            }
        }
    }
}
