#include "common.h"
#include "field_msg.h"

extern u8 *gMsgBuiltBuffer; /* buffer for a script built in memory */
extern s16 gMsgBuiltinPending;
extern u8 *gSaveData; /* the saved game's state */

typedef struct {
    s8 byte[3];
} Code3;

extern Code3 gMsgBuiltinStartCode;
extern Code3 gMsgBuiltinMiddleCode;

void MsgBufferAlloc(void);
void MsgReset(void);

/* Runs a built-in message (id 0x1FFF) with gMsgBuiltinPending (likely a sound) in it,
 * once no message sound is playing. */
void MsgRunBuiltin(void) {
    Code3 start = gMsgBuiltinStartCode;
    Code3 middle = gMsgBuiltinMiddleCode;
    u8 end;
    u8 last;
    s32 handle;

    (void)&last; /* puts `last` below `end` on the stack */
    *(s8 *)&end = -1; /* the disc loads -1, not 255 */
    last = 2;
    handle = gChannels[0].handle;
    if (handle != -1) {
        gMsgBuiltinPending = -1;
        return;
    }
    if (gMsgBuiltinPending != handle) {
        MsgBufferAlloc();
        sysMemset(gMsgBuiltBuffer, 0, 0x400);
        sysMemcpy(gMsgBuiltBuffer, &start, 3);
        sysMemcpy(gMsgBuiltBuffer + 3, &gMsgBuiltinPending, 2);
        sysMemcpy(gMsgBuiltBuffer + 5, &end, 1);
        sysMemcpy(gMsgBuiltBuffer + 6, &middle, 3);
        sysMemcpy(gMsgBuiltBuffer + 9, &gMsgBuiltinPending, 2);
        sysMemcpy(gMsgBuiltBuffer + 0xB, &end, 1);
        sysMemcpy(gMsgBuiltBuffer + 0xC, &last, 1);
        MsgReset();
        gMsg.id = 0x1FFF;
        gMsg.script = gMsgBuiltBuffer;
        gSaveData[0x22] |= 0x80; /* bit 7 of the page flags */
        gMsgBuiltinPending = handle;
    }
}
