#include "common.h"
#include "field_msg.h"

void MsgBoxesInit(void) {
    s32 i;
    u8 kind = 0xFF;

    for (i = 1; i >= 0; i--) {
        gBoxes[i].kind = kind;
    }
}
