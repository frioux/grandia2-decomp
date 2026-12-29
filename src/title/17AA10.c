#include "common.h"
#include "slots.h"

extern char D_0018CD60[];
extern char D_0018CDA0[];

void CardFileName(u8 value, char *out) {
    (*(void (**)(char *, char *, char *, s32))sprintfSlot)(out, D_0018CDA0, D_0018CD60, value);
}
