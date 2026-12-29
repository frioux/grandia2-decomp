/* The message file of the roll: finding a message's script and cutting a line out of it. */
#include "common.h"
#include "slots.h"

extern s32 *gMsgCursor;

extern u16 *gMsgIndex;  /* the map's message index */
extern u8 *gMsgData;   /* the map's message data */

/* The address of message `id`'s script, or -1. */
u8 *EvtScnrFind(u16 id) {
    u16 *entry;
    u16 found;
    u16 offset;

    entry = gMsgIndex;
    if (entry == (u16 *)-1) {
    fail:
        return (u8 *)-1;
    }
    while (1) {
        found = *entry++;
        offset = *entry++;
        if (offset == 0xFFFF) {
            goto fail;
        }
        if (found == id) {
            return gMsgData + offset * 8;
        }
    }
}

/* copies line `page` of the roll's message to `out`; returns its number of characters */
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
            if ((current == page) && *text >= 0x20) {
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

/* takes a message file: an offset to the data, then the index */
void MsgSetMapData(s32 *file) {
    gMsgCursor = file;
    if (file != 0) {
        gMsgIndex = (u16 *) (((u8 *) file) + 4);
        gMsgData = ((u8 *) file) + (*file);
    } else {
        gMsgIndex = (u16 *) 0xFFFFFFFF;
        gMsgData = (u8 *) 0xFFFFFFFF;
    }
    gMsgCursor = (s32 *) 0xFFFFFFFF;
}
