#include "common.h"
#include "field_msg.h"
#include "field_pad.h"

extern u8 gPartyPickCursor; /* cursor */
extern u8 gPartyPickCount; /* entries */
extern s16 gPartyPickMessage;

typedef struct {
    s32 count;
    s32 value[1];
} List;

void PartyPickInput(List *list) {
    if (gMsg.id == MSG_NONE) {
        if (gFieldPad->pressed & PAD_LEFT) {
            if ((s8)--gPartyPickCursor < 0) {
                gPartyPickCursor = gPartyPickCount - 1;
            }
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            if ((s8)++gPartyPickCursor > (s8)gPartyPickCount - 1) {
                gPartyPickCursor = 0;
            }
        }
        if (gFieldPad->pressed & PAD_A) {
            s32 v = list->value[(s8)gPartyPickCursor] + 0x4800;
            gPartyPickMessage = v;
        }
    }
}
