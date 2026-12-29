#include "common.h"
#include "slots.h"

extern char gSaveFileNamePrefix[];

void SaveFileName(u8 value, char *out) {
    (*(void (**)(char *, char *, char *, s32))sprintfSlot)(out, STR_00244A90, gSaveFileNamePrefix, value);
}
