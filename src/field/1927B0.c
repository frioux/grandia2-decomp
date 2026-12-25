#include "common.h"
#include "field_msg.h"

void MsgPortraitShow(u16 index, u8 face, u8 side);

/* Script code 0x18: shows `face` on `side`, or with face 0xFF removes it. */
void MsgPortraitSet(u8 face, u8 side) {
    s32 i;

    for (i = side != 0; i < MSG_PORTRAITS; i++) {
        if (face == 0xFF) {
            if (gPortraits[i].side == side) {
                gPortraits[i].state = 2;
                gPortraits[i].face = face;
                gPortraits[i].loaded = face;
                gPortraits[i].named = face;
                gPortraits[i].nameLength = 0;
                return;
            }
        } else if (gPortraits[i].state == 0xFF || gPortraits[i].side == side) {
            MsgPortraitShow(i, face, side);
            return;
        }
    }
}
