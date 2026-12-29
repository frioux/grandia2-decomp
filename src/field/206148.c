#include "common.h"
#include "slots.h"

extern void SaveRowTextDraw(s32, s32);

void func_00206148(s32 which) {
    switch (which) {
    case 1:
        SaveRowTextDraw(0x6000, 0);
        break;
    case 2:
        SaveRowTextDraw(0x7000, 0);
        break;
    case 3:
        SaveRowTextDraw(0x9000, 0);
        break;
    case 4:
        SaveRowTextDraw(0xA000, 0);
        break;
    case 5:
        SaveRowTextDraw(0xB000, 0);
        break;
    }
}

extern s32 gMcOperation;
extern void McFormat(s32);

s32 func_002061B8(s32 port) {
    u8 info[0x40];

    gMcOperation = 7;
    if ((*(s32 (**)(s32, u8 *)) mcGetDiskInfoSlot)(port, info) != 0xFFFFFF03) {
        return 0;
    }
    McFormat(port);
    return 0;
}
