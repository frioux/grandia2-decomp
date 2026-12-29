#include "common.h"

extern s32 gFieldError;
extern s32 gNoteLogNameTables;

s32 FieldErrorGet(void) {
    return gFieldError;
}

s32 NoteLogNameGet(u32 arg0) {
    u32 temp_a0;
    s32 *temp_new;
    temp_a0 = arg0 >> 0x10;
    if (((s32) temp_a0) < 0) {
        return 0;
    }
    temp_new = (u8 *) (((arg0 & 0xF) * 4) + (*((s32 *) ((temp_a0 * 4) + ((u8 *) (&gNoteLogNameTables))))));
    return *temp_new;
}
