#include "common.h"

extern void ChrLadderStart(void *, f32);
extern void *PartyMemberGet(s32);

void OccPlayerLadderForward(s32 arg0) {
    s32 var_s0;
    s32 var_s1;
    void *temp_s2;
    u8 *new_var3;
    short new_var4;
    u8 *new_var2;
    void *temp_v0;
    int new_var;
    temp_s2 = arg0 + 0x20;
    var_s1 = 0;
    var_s0 = 0;
    do {
    }
    while (0);
    new_var3 = (u8 *) temp_s2;
    do {
        new_var = 1;
        temp_v0 = PartyMemberGet(var_s0);
        if (temp_v0 != 0) {
            new_var2 = (u8 *) temp_v0;
            new_var4 = *((s16 *) (new_var2 + 6));
            var_s1 = ((new_var4 ^ 2) == 0) ? (var_s1 + new_var) : (var_s1);
        }
        var_s0 += new_var;
    }
    while (var_s0 < 4);
    if (var_s1 == 0) {
        ChrLadderStart(temp_s2, *((f32 *) (new_var3 + 0x18)));
        if (1) {
        }
    }
}
