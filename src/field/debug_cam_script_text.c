/*
 * The camera scripts' commands as the debug page sees them: finding one,
 * writing it and its arguments as text, and which arguments can be edited.
 */
#include "common.h"
#include "slots.h"

#define Name(buffer, name) (*(void (**)(char *, const char *))sprintfSlot)(buffer, name)

extern s32 gDebugCamScript;
extern s16 gDebugCamScriptCount;
extern s8 gDebugCamScriptMarks[200]; /* the edited command's text */
extern s16 gDebugCamScriptArgCount; /* arguments of the command being edited */
extern s8 gScriptArgKinds[8]; /* and each one's kind */

/* A command of a camera script: its opcode and as many arguments as that takes. */
typedef struct {
    s32 opcode;
    s32 arg[6];
} CamScriptCommand;

u8 *CamScriptNextCommand(u8 *command);
extern void DebugCamScriptAppendArg(char *, s32, s32);
extern void CamScriptFormatArg(char *, s32, s32);
s32 DebugCamScriptArgKind(s32 value, s32 kind);

u8 *DebugCamScriptNthCommand(s32 index) {
    u8 *command;
    s32 i;

    if (index == 0) {
        return gDebugCamScript;
    }
    command = gDebugCamScript;
    for (i = 0; command != 0;) {
        i++;
        command = CamScriptNextCommand(command);
        if (i == index) {
            break;
        }
    }
    return command;
}

void DebugCamScriptCountCommands(void) {
    s32 count = 0;
    u8 *command;

    for (command = gDebugCamScript; command != 0; command = CamScriptNextCommand(command)) {
        count++;
    }
    gDebugCamScriptCount = count;
}

/* writes a camera script command as text and returns the one after it */
u8 *DebugCamScriptFormatCommand(char *buffer, CamScriptCommand *command) {

    switch (command->opcode) {
    case 0x10001:
        Name(buffer, STR_0023F3B0);
        command = (CamScriptCommand *)((u8 *)command + 0x4);
        break;
    case 0x10024:
        Name(buffer, STR_0023F3B8);
        command = (CamScriptCommand *)((u8 *)command + 0x4);
        break;
    case 0x10015:
        Name(buffer, STR_0023F3C0);
        DebugCamScriptAppendArg(buffer, command->arg[0], 4);
        command = (CamScriptCommand *)((u8 *)command + 0x8);
        break;
    case 0x10021:
        Name(buffer, STR_0023F3C8);
        DebugCamScriptAppendArg(buffer, command->arg[0], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x8);
        break;
    case 0x10022:
        Name(buffer, STR_0023F3D0);
        DebugCamScriptAppendArg(buffer, command->arg[0], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x8);
        break;
    case 0x10046:
        Name(buffer, STR_0023F3D8);
        DebugCamScriptAppendArg(buffer, command->arg[0], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x8);
        break;
    case 0x10047:
        Name(buffer, STR_0023F3E0);
        DebugCamScriptAppendArg(buffer, command->arg[0], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x8);
        break;
    case 0x10048:
        Name(buffer, STR_0023F3E8);
        DebugCamScriptAppendArg(buffer, command->arg[0], 4);
        command = (CamScriptCommand *)((u8 *)command + 0x8);
        break;
    case 0x10011:
        Name(buffer, STR_0023F3F0);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 4);
        command = (CamScriptCommand *)((u8 *)command + 0x10);
        break;
    case 0x10012:
        Name(buffer, STR_0023F3F8);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 4);
        command = (CamScriptCommand *)((u8 *)command + 0x10);
        break;
    case 0x10013:
        Name(buffer, STR_0023F400);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 4);
        command = (CamScriptCommand *)((u8 *)command + 0x10);
        break;
    case 0x10014:
        Name(buffer, STR_0023F408);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 4);
        command = (CamScriptCommand *)((u8 *)command + 0x10);
        break;
    case 0x10061:
        Name(buffer, STR_0023F410);
        DebugCamScriptAppendArg(buffer, command->arg[0], 3);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 2);
        DebugCamScriptAppendArg(buffer, command->arg[3], 4);
        command = (CamScriptCommand *)((u8 *)command + 0x14);
        break;
    case 0x10062:
        Name(buffer, STR_0023F418);
        DebugCamScriptAppendArg(buffer, command->arg[0], 3);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 2);
        DebugCamScriptAppendArg(buffer, command->arg[3], 4);
        command = (CamScriptCommand *)((u8 *)command + 0x14);
        break;
    case 0x10023:
        Name(buffer, STR_0023F420);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 2);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10025:
        Name(buffer, STR_0023F428);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 2);
        DebugCamScriptAppendArg(buffer, command->arg[3], 2);
        DebugCamScriptAppendArg(buffer, command->arg[4], 4);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10043:
        Name(buffer, STR_0023F430);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10031:
        Name(buffer, STR_0023F438);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10032:
        Name(buffer, STR_0023F440);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10033:
        Name(buffer, STR_0023F448);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10037:
        Name(buffer, STR_0023F450);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10051:
        Name(buffer, STR_0023F458);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10052:
        Name(buffer, STR_0023F460);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10053:
        Name(buffer, STR_0023F468);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10054:
        Name(buffer, STR_0023F470);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x18);
        break;
    case 0x10034:
        Name(buffer, STR_0023F478);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 3);
        DebugCamScriptAppendArg(buffer, command->arg[5], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x1C);
        break;
    case 0x10035:
        Name(buffer, STR_0023F480);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 3);
        DebugCamScriptAppendArg(buffer, command->arg[5], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x1C);
        break;
    case 0x10036:
        Name(buffer, STR_0023F488);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 3);
        DebugCamScriptAppendArg(buffer, command->arg[5], 5);
        command = (CamScriptCommand *)((u8 *)command + 0x1C);
        break;
    case 0x1FFFF:
        Name(buffer, STR_0023F490);
        command = NULL;
        break;
    case 0x1FFFE:
        Name(buffer, STR_0023F498);
        command = NULL;
        break;
    default:
        Name(buffer, STR_0023F4A0);
        command = NULL;
        break;
    }
    return (u8 *)command;
}

/* the command after this one, by the size of its arguments */
u8 *CamScriptNextCommand(u8 *command) {
    if (command != NULL) {
        switch (((CamScriptCommand *)command)->opcode) {
        case 0x10001:
        case 0x10024:
            command += 4;
            break;
        case 0x1FFFE:
        case 0x1FFFF:
            command = NULL;
            break;
        case 0x10015:
            command += 8;
            break;
        case 0x10021:
        case 0x10022:
        case 0x10046:
        case 0x10047:
        case 0x10048:
            command += 8;
            break;
        case 0x10011:
        case 0x10012:
        case 0x10013:
        case 0x10014:
            command += 0x10;
            break;
        case 0x10061:
        case 0x10062:
            command += 0x14;
            break;
        case 0x10023:
        case 0x10025:
        case 0x10031:
        case 0x10032:
        case 0x10033:
        case 0x10037:
        case 0x10043:
        case 0x10051:
        case 0x10052:
        case 0x10053:
        case 0x10054:
            command += 0x18;
            break;
        case 0x10034:
        case 0x10035:
        case 0x10036:
            command += 0x1C;
            break;
        default:
            command = NULL;
            break;
        }
    }
    return command;
}

void DebugCamScriptAppendArg(char *buffer, s32 value, s32 kind) {
    char text[16];

    CamScriptFormatArg(text, value, kind);
    (*(s32 (**)(char *, char *))strcatSlot)(buffer, text);
    if (kind & 2) {
        (*(s32 (**)(char *, char *))strcatSlot)(buffer, STR_0023F4A8);
    } else if (kind & 4) {
        (*(s32 (**)(char *, char *))strcatSlot)(buffer, STR_0023F4B0);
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

void DebugCamScriptMarksClear(void) {
    s32 i;

    for (i = 0; i < 200; i++) {
        gDebugCamScriptMarks[i] = 0;
    }
}

s32 DebugCamScriptMarksAny(void) {
    s32 i;

    for (i = 0; i < 200; i++) {
        if (gDebugCamScriptMarks[i] != 0) {
            return 1;
        }
    }
    return 0;
}

void CamScriptArgKinds(CamScriptCommand *command) {
    s32 i;

    for (i = 0; i < 8; i++) {
        gScriptArgKinds[i] = -1;
    }
    switch (command->opcode) {
    case 0x10001:
    case 0x10024:
    case 0x1FFFE:
    case 0x1FFFF:
        gDebugCamScriptArgCount = 0;
        break;
    case 0x10015:
        gScriptArgKinds[0] = DebugCamScriptArgKind(command->arg[0], 0);
        gDebugCamScriptArgCount = 1;
        break;
    case 0x10021:
    case 0x10022:
    case 0x10046:
    case 0x10047:
        gScriptArgKinds[0] = DebugCamScriptArgKind(command->arg[0], 1);
        gDebugCamScriptArgCount = 1;
        break;
    case 0x10011:
    case 0x10012:
    case 0x10013:
    case 0x10014:
        gScriptArgKinds[0] = DebugCamScriptArgKind(command->arg[0], 0);
        gScriptArgKinds[1] = DebugCamScriptArgKind(command->arg[1], 0);
        gScriptArgKinds[2] = DebugCamScriptArgKind(command->arg[2], 0);
        gDebugCamScriptArgCount = 3;
        break;
    case 0x10061:
    case 0x10062:
        gScriptArgKinds[0] = DebugCamScriptArgKind(command->arg[0], 1);
        gScriptArgKinds[1] = DebugCamScriptArgKind(command->arg[1], 0);
        gScriptArgKinds[2] = DebugCamScriptArgKind(command->arg[2], 0);
        gScriptArgKinds[3] = DebugCamScriptArgKind(command->arg[3], 0);
        gDebugCamScriptArgCount = 4;
        break;
    case 0x10023:
        gScriptArgKinds[0] = DebugCamScriptArgKind(command->arg[0], 0);
        gScriptArgKinds[1] = DebugCamScriptArgKind(command->arg[1], 0);
        gScriptArgKinds[2] = DebugCamScriptArgKind(command->arg[2], 0);
        gScriptArgKinds[3] = DebugCamScriptArgKind(command->arg[3], 1);
        gScriptArgKinds[4] = DebugCamScriptArgKind(command->arg[4], 1);
        gDebugCamScriptArgCount = 5;
        break;
    case 0x10031:
    case 0x10032:
    case 0x10033:
    case 0x10037:
    case 0x10043:
    case 0x10051:
    case 0x10052:
    case 0x10053:
    case 0x10054:
        gScriptArgKinds[0] = DebugCamScriptArgKind(command->arg[0], 0);
        gScriptArgKinds[1] = DebugCamScriptArgKind(command->arg[1], 0);
        gScriptArgKinds[2] = DebugCamScriptArgKind(command->arg[2], 1);
        gScriptArgKinds[3] = DebugCamScriptArgKind(command->arg[3], 1);
        gScriptArgKinds[4] = DebugCamScriptArgKind(command->arg[4], 1);
        gDebugCamScriptArgCount = 5;
        break;
    case 0x10034:
    case 0x10035:
    case 0x10036:
        gScriptArgKinds[0] = DebugCamScriptArgKind(command->arg[0], 0);
        gScriptArgKinds[1] = DebugCamScriptArgKind(command->arg[1], 0);
        gScriptArgKinds[2] = DebugCamScriptArgKind(command->arg[2], 1);
        gScriptArgKinds[3] = DebugCamScriptArgKind(command->arg[3], 1);
        gScriptArgKinds[4] = DebugCamScriptArgKind(command->arg[4], 1);
        gScriptArgKinds[5] = DebugCamScriptArgKind(command->arg[5], 1);
        gDebugCamScriptArgCount = 6;
        break;
    }
}

/* 0 or 1 as asked, 2 for the symbolic values */
s32 DebugCamScriptArgKind(s32 value, s32 kind) {
    switch (value) {
    case 0x7FFFFFF0:
    case 0x7FFFFFFA ... 0x7FFFFFFF:
        return 2;
    }
    return kind & 1;
}
