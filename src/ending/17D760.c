#include "common.h"

extern u16 *gMsgIndex;  /* the map's message index */
extern u8 *gMsgData;   /* the map's message data */

/* Runs a script that is not one of the map's messages, as message 0. */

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
