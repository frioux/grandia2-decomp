#include "common.h"

/* the command after this one, by the size of its arguments */
u8 *CamScriptNextCommand(u8 *command) {
    if (command != NULL) {
        switch (*(s32 *)command) {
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
