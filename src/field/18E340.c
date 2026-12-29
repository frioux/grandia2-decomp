#include "common.h"
#include "slots.h"

extern void CamScriptFormatArg(char *, s32, s32);

void DebugCamScriptAppendArg(s32 buffer, s32 value, s32 kind) {
    char text[16];

    CamScriptFormatArg(text, value, kind);
    (*(s32 (**)(s32, char *))func_0029C1D0Slot)(buffer, text);
    if (kind & 2) {
        (*(s32 (**)(s32, char *))func_0029C1D0Slot)(buffer, STR_0023F4A8);
    } else if (kind & 4) {
        (*(s32 (**)(s32, char *))func_0029C1D0Slot)(buffer, STR_0023F4B0);
    }
}


/* a command argument as text: the symbolic values by name, numbers as integer
 * or float */
void CamScriptFormatArg(char *buffer, s32 value, s32 kind) {
    char unused[0x40]; /* the frame holds 64 more bytes than is used */
    union {
        s32 i;
        f32 f;
    } u;

    u.i = value;
    switch (u.i) {
    case 0x7FFFFFFF:
        sprintf(buffer, STR_0023F4B8);
        break;
    case 0x7FFFFFFE:
        sprintf(buffer, STR_0023F4C0);
        break;
    case 0x7FFFFFFD:
        sprintf(buffer, STR_0023F4C8);
        break;
    case 0x7FFFFFFC:
        sprintf(buffer, STR_0023F4D0);
        break;
    case 0x7FFFFFFB:
        (*(void (**)(char *, char *))strcpySlot)(buffer, STR_0023F4D8);
        break;
    case 0x7FFFFFFA:
        sprintf(buffer, STR_0023F4E0);
        break;
    case 0x7FFFFFF0:
        sprintf(buffer, STR_0023F4E8);
        break;
    default:
        if (kind & 1) {
            (*(void (**)(char *, char *, ...))sprintfSlot)(buffer, STR_0023F4F0, u.i);
        } else {
            (*(void (**)(char *, char *, ...))sprintfSlot)(buffer, STR_0023F4F8, &u);
        }
        break;
    }
}
