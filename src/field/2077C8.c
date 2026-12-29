#include "common.h"
#include "slots.h"

extern s32 D_00244D58;
extern s32 gNoteLogEntries;

void NoteLogClear(void) {
    s32 *temp_a0;
    s32 *var_s1;
    s32 var_s0;
    var_s1 = &gNoteLogEntries;
    var_s0 = 0x63;
    do {
        temp_a0 = var_s1;
        var_s1 += 8;
        (*((s32 (**)(s32 *, s32 *)) strcpySlot))(temp_a0, &D_00244D58);
  do { var_s0 -= 1; } while (0); /* matching quirk */
    }
    while (var_s0 >= 0);
}
