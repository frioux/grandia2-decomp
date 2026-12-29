#include "common.h"
#include "slots.h"

extern s32 CamScriptNextCommand(s32);
extern s32 gDebugCamScript;
extern s16 gDebugCamScriptCount;

s32 DebugCamScriptNthCommand(s32 index) {
    s32 command;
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
    s32 command;

    for (command = gDebugCamScript; command != 0; command = CamScriptNextCommand(command)) {
        count++;
    }
    gDebugCamScriptCount = count;
}

extern void DebugCamScriptAppendArg(char *, s32, s32);

typedef struct {
    s32 opcode;
    s32 arg[6];
} Command;

#define Name(buffer, name) (*(void (**)(char *, const char *))sprintfSlot)(buffer, name)

/* writes a camera script command as text and returns the one after it */
u8 *DebugCamScriptFormatCommand(char *buffer, Command *command) {

    switch (command->opcode) {
    case 0x10001:
        Name(buffer, STR_0023F3B0);
        command = (Command *)((u8 *)command + 0x4);
        break;
    case 0x10024:
        Name(buffer, STR_0023F3B8);
        command = (Command *)((u8 *)command + 0x4);
        break;
    case 0x10015:
        Name(buffer, STR_0023F3C0);
        DebugCamScriptAppendArg(buffer, command->arg[0], 4);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10021:
        Name(buffer, STR_0023F3C8);
        DebugCamScriptAppendArg(buffer, command->arg[0], 5);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10022:
        Name(buffer, STR_0023F3D0);
        DebugCamScriptAppendArg(buffer, command->arg[0], 5);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10046:
        Name(buffer, STR_0023F3D8);
        DebugCamScriptAppendArg(buffer, command->arg[0], 5);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10047:
        Name(buffer, STR_0023F3E0);
        DebugCamScriptAppendArg(buffer, command->arg[0], 5);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10048:
        Name(buffer, STR_0023F3E8);
        DebugCamScriptAppendArg(buffer, command->arg[0], 4);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10011:
        Name(buffer, STR_0023F3F0);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 4);
        command = (Command *)((u8 *)command + 0x10);
        break;
    case 0x10012:
        Name(buffer, STR_0023F3F8);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 4);
        command = (Command *)((u8 *)command + 0x10);
        break;
    case 0x10013:
        Name(buffer, STR_0023F400);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 4);
        command = (Command *)((u8 *)command + 0x10);
        break;
    case 0x10014:
        Name(buffer, STR_0023F408);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 4);
        command = (Command *)((u8 *)command + 0x10);
        break;
    case 0x10061:
        Name(buffer, STR_0023F410);
        DebugCamScriptAppendArg(buffer, command->arg[0], 3);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 2);
        DebugCamScriptAppendArg(buffer, command->arg[3], 4);
        command = (Command *)((u8 *)command + 0x14);
        break;
    case 0x10062:
        Name(buffer, STR_0023F418);
        DebugCamScriptAppendArg(buffer, command->arg[0], 3);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 2);
        DebugCamScriptAppendArg(buffer, command->arg[3], 4);
        command = (Command *)((u8 *)command + 0x14);
        break;
    case 0x10023:
        Name(buffer, STR_0023F420);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 2);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10025:
        Name(buffer, STR_0023F428);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 2);
        DebugCamScriptAppendArg(buffer, command->arg[3], 2);
        DebugCamScriptAppendArg(buffer, command->arg[4], 4);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10043:
        Name(buffer, STR_0023F430);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10031:
        Name(buffer, STR_0023F438);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10032:
        Name(buffer, STR_0023F440);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10033:
        Name(buffer, STR_0023F448);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10037:
        Name(buffer, STR_0023F450);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10051:
        Name(buffer, STR_0023F458);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10052:
        Name(buffer, STR_0023F460);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10053:
        Name(buffer, STR_0023F468);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10054:
        Name(buffer, STR_0023F470);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10034:
        Name(buffer, STR_0023F478);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 3);
        DebugCamScriptAppendArg(buffer, command->arg[5], 5);
        command = (Command *)((u8 *)command + 0x1C);
        break;
    case 0x10035:
        Name(buffer, STR_0023F480);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 3);
        DebugCamScriptAppendArg(buffer, command->arg[5], 5);
        command = (Command *)((u8 *)command + 0x1C);
        break;
    case 0x10036:
        Name(buffer, STR_0023F488);
        DebugCamScriptAppendArg(buffer, command->arg[0], 2);
        DebugCamScriptAppendArg(buffer, command->arg[1], 2);
        DebugCamScriptAppendArg(buffer, command->arg[2], 3);
        DebugCamScriptAppendArg(buffer, command->arg[3], 3);
        DebugCamScriptAppendArg(buffer, command->arg[4], 3);
        DebugCamScriptAppendArg(buffer, command->arg[5], 5);
        command = (Command *)((u8 *)command + 0x1C);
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
