#include "common.h"
#include "field_msg.h"
#include "slots.h"

/* empties the three speaker portraits */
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

extern u8 *gMsgFaceData;
extern u8 msgFaceTexList[];

typedef struct {
    s32 word[7];
} Words28; /* copied to the stack and not used */

extern Words28 gMsgPortraitUnused;

/* Loads picture `index` of the chunked block at gMsgFaceData (chunk: tag, size,
 * data) after its first chunk. */
void MsgPortraitUpload(s32 slot, s32 index) {
    Words28 unused = gMsgPortraitUnused;
    u8 *chunk = gMsgFaceData;
    s32 i;

    chunk += 4;
    chunk += *(s32 *)chunk + 4;
    for (i = 0; i < index; i++) {
        chunk += 4;
        chunk += *(s32 *)chunk + 4;
    }
    chunk += 0x10;
    (*(s32 (**)(u8 *))njSetTextureSlot)(msgFaceTexList);
    (*(s32 (**)(s32, u8 *, s32, s32))njReLoadTextureNumSlot)(slot, chunk, 0x40800000, 0);
}
