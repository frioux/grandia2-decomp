#include "common.h"

extern void MsgWinUpdate();
extern void MsgSoundState();
extern void MsgUpdate();
extern void MsgScriptTick();
extern void MsgFrameEnd();
extern void MsgHighlightClear();
extern s32 FieldHeapAlloc(s32);
extern s32 gMsgBuiltBuffer;

void MsgFrameUpdate(void) {
    MsgScriptTick();
    MsgUpdate();
    MsgWinUpdate();
    MsgSoundState();
}

void MsgFrameDraw(void) {
    MsgHighlightClear();
    MsgFrameEnd();
}

void MsgBufferAlloc(void) {
    if (gMsgBuiltBuffer == 0) {
        gMsgBuiltBuffer = FieldHeapAlloc(0x400);
    }
}
