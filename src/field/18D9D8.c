#include "common.h"
#include "slots.h"

extern s32 CamScriptNextCommand(s32);
extern s32 D_00236C48;
extern s16 D_00236C4C;

s32 func_0018D9D8(s32 arg0) {
    s32 var_s0;
    s32 var_v0;

    if (arg0 == 0) {
        return D_00236C48;
    }
    var_s0 = 0;
    var_v0 = D_00236C48;
loop_3:
    if (var_v0 != 0) {
        var_s0 += 1;
        var_v0 = CamScriptNextCommand(var_v0);
        if (var_s0 != arg0) {
            goto loop_3;
        }
    }
    return var_v0;
}

void func_0018DA38(void) {
    s32 var_s0;
    s32 temp_v0;
    s32 var_a0;
    var_s0 = 0;
    if (D_00236C48 != 0) {
        var_a0 = D_00236C48;
        do {
            var_s0 += 1;
            temp_v0 = (var_a0 = CamScriptNextCommand(var_a0));
        }
        while (temp_v0 != 0);
    }
    D_00236C4C = var_s0;
}

extern void func_0018E340(char *, s32, s32);

typedef struct {
    s32 opcode;
    s32 arg[6];
} Command;

#define Name(buffer, name) (*(void (**)(char *, const char *))sprintfSlot)(buffer, name)

/* writes a camera script command as text and returns the one after it */
u8 *func_0018DA98(char *buffer, Command *command) {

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
        func_0018E340(buffer, command->arg[0], 4);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10021:
        Name(buffer, STR_0023F3C8);
        func_0018E340(buffer, command->arg[0], 5);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10022:
        Name(buffer, STR_0023F3D0);
        func_0018E340(buffer, command->arg[0], 5);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10046:
        Name(buffer, STR_0023F3D8);
        func_0018E340(buffer, command->arg[0], 5);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10047:
        Name(buffer, STR_0023F3E0);
        func_0018E340(buffer, command->arg[0], 5);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10048:
        Name(buffer, STR_0023F3E8);
        func_0018E340(buffer, command->arg[0], 4);
        command = (Command *)((u8 *)command + 0x8);
        break;
    case 0x10011:
        Name(buffer, STR_0023F3F0);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 4);
        command = (Command *)((u8 *)command + 0x10);
        break;
    case 0x10012:
        Name(buffer, STR_0023F3F8);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 4);
        command = (Command *)((u8 *)command + 0x10);
        break;
    case 0x10013:
        Name(buffer, STR_0023F400);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 4);
        command = (Command *)((u8 *)command + 0x10);
        break;
    case 0x10014:
        Name(buffer, STR_0023F408);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 4);
        command = (Command *)((u8 *)command + 0x10);
        break;
    case 0x10061:
        Name(buffer, STR_0023F410);
        func_0018E340(buffer, command->arg[0], 3);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 2);
        func_0018E340(buffer, command->arg[3], 4);
        command = (Command *)((u8 *)command + 0x14);
        break;
    case 0x10062:
        Name(buffer, STR_0023F418);
        func_0018E340(buffer, command->arg[0], 3);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 2);
        func_0018E340(buffer, command->arg[3], 4);
        command = (Command *)((u8 *)command + 0x14);
        break;
    case 0x10023:
        Name(buffer, STR_0023F420);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 2);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10025:
        Name(buffer, STR_0023F428);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 2);
        func_0018E340(buffer, command->arg[3], 2);
        func_0018E340(buffer, command->arg[4], 4);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10043:
        Name(buffer, STR_0023F430);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10031:
        Name(buffer, STR_0023F438);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10032:
        Name(buffer, STR_0023F440);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10033:
        Name(buffer, STR_0023F448);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10037:
        Name(buffer, STR_0023F450);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10051:
        Name(buffer, STR_0023F458);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10052:
        Name(buffer, STR_0023F460);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10053:
        Name(buffer, STR_0023F468);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10054:
        Name(buffer, STR_0023F470);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 5);
        command = (Command *)((u8 *)command + 0x18);
        break;
    case 0x10034:
        Name(buffer, STR_0023F478);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 3);
        func_0018E340(buffer, command->arg[5], 5);
        command = (Command *)((u8 *)command + 0x1C);
        break;
    case 0x10035:
        Name(buffer, STR_0023F480);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 3);
        func_0018E340(buffer, command->arg[5], 5);
        command = (Command *)((u8 *)command + 0x1C);
        break;
    case 0x10036:
        Name(buffer, STR_0023F488);
        func_0018E340(buffer, command->arg[0], 2);
        func_0018E340(buffer, command->arg[1], 2);
        func_0018E340(buffer, command->arg[2], 3);
        func_0018E340(buffer, command->arg[3], 3);
        func_0018E340(buffer, command->arg[4], 3);
        func_0018E340(buffer, command->arg[5], 5);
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
