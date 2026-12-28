/* Parked: score 140. The constants 31 and 23 get each other's registers. */
/* score 175: same size as the disc, different instructions. */
#include "common.h"
#include "slots.h"

extern u8 *EvtScnrFind(u16);

s32 EvtMsgGetLine(s32 page, char *out) {
    s32 current = 0;
    s32 lines = 0;
    u8 *text;
    u8 *start;
    s32 length;
    start = EvtScnrFind(0x1000);
    if (start != (u8 *)-1) {
        if ((*start) < 3) {
            *out = 0;
            return 0;
        }
        start += 2;
        length = 1;
        text = start;
        for (;;) {
            if ((current == page) && ((*text) < 0x20)) {
                lines++;
            }
            if ((*text) == 0x1F) {
                if (current == page) {
                    break;
                }
                current++;
                length = 1;
                start = text + 1;
            }
            if (((*(text++)) == 0x17) && ((*(text++)) == 0)) {
                break;
            }
            length++;
        }
        {
            s32 k = length - 1;
            (*((void (**)(char *, u8 *, s32)) memcpySlot))(out, start, k);
            out[k] = 0;
        }
    } else {
        *out = 0;
    }
    return lines;
}
