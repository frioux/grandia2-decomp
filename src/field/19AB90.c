#include "common.h"
#include "field_msg.h"
#include "field_pad.h"
#include "field_partypick.h"

extern u8 gPartyPickCursor; /* cursor */
extern u8 gPartyPickCount; /* entries */
extern s16 gPartyPickMessage;

/* left and right move the cursor; A asks for the message of the member under it */
void PartyPickInput(PartyPickScreen *screen) {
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
            s32 message = screen->member[(s8)gPartyPickCursor] + 0x4800;
            gPartyPickMessage = message;
        }
    }
}
