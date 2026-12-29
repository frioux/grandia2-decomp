#include "common.h"
#include "field_msg.h"

extern u16 *gMsgMapIndex;  /* the map's message index */
extern u8 *gMsgMapData;   /* the map's message data */

/* Runs a script that is not one of the map's messages, as message 0. */
s32 MsgRunScript(u8 *script, u8 force) {
    if (gMsg.id != MSG_NONE) {
        MsgClose();
    }
    MsgReset();
    gMsg.id = 0;
    gMsg.forcedBox = force;
    gMsg.script = script;
    return 0;
}

/* The address of message `id`'s script, or -1. */
u8 *EvtScnrFind(u16 id) {
    u16 *entry;
    u16 found;
    u16 offset;

    entry = gMsgMapIndex;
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
            return gMsgMapData + offset * 8;
        }
    }
}
