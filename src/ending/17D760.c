#include "common.h"

extern u16 *D_00182868;  /* the map's message index */
extern u8 *D_0018286C;   /* the map's message data */

/* Runs a script that is not one of the map's messages, as message 0. */

/* The address of message `id`'s script, or -1. */
u8 *func_0017D760(u16 id) {
    u16 *entry;
    u16 found;
    u16 offset;

    entry = D_00182868;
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
            return D_0018286C + offset * 8;
        }
    }
}
