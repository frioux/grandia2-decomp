#include "common.h"

typedef struct {
    s32 opcode;
    s32 arg[6];
} Command;

extern s8 gDebugCamScriptMarks[200]; /* the edited command's text */
extern s16 gDebugCamScriptArgCount; /* arguments of the command being edited */
extern s8 gScriptArgKinds[8]; /* and each one's kind */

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

s32 DebugCamScriptArgKind(s32 value, s32 kind);

void CamScriptArgKinds(Command *command) {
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
