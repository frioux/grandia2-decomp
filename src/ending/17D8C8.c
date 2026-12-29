#include "common.h"

extern s32 *gMsgCursor;
extern s32 *gMsgIndex;
extern void *gMsgData;

void MsgSetMapData(s32 *arg0) {
    gMsgCursor = arg0;
    if (arg0 != 0) {
        gMsgIndex = (s32 *) (((u8 *) arg0) + 4);
        gMsgData = (s32 *) (((u8 *) arg0) + (*arg0));
    } else {
        gMsgIndex = (s32 *) 0xFFFFFFFF;
        gMsgData = (void *) 0xFFFFFFFF;
    }
    gMsgCursor = (s32 *) 0xFFFFFFFF;
}
