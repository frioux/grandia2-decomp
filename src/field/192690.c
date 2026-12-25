#include "common.h"
#include "field_msg.h"

void MsgPortraitsInit(void) {
    s32 i;

    for (i = 0; i < MSG_PORTRAITS; i++) {
        gPortraits[i].face = 0xFF;
        gPortraits[i].state = 0xFF;
        gPortraits[i].loaded = 0xFF;
        gPortraits[i].named = 0xFF;
        gPortraits[i].nameLength = 0;
    }
}
