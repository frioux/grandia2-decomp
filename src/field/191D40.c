#include "common.h"

extern void MsgPageDismiss();
extern void MsgSoundState();
extern void MsgUpdate();
extern void MsgScriptTick();
extern void func_00191CC8();
extern void MsgHighlightClear();
extern s32 func_00208B40(s32);
extern s32 gMsgBuiltBuffer;

void MsgFrameUpdate(void) {
    MsgScriptTick();
    MsgUpdate();
    MsgPageDismiss();
    MsgSoundState();
}

void MsgFrameDraw(void) {
    MsgHighlightClear();
    func_00191CC8();
}

void MsgBufferAlloc(void) {
    if (gMsgBuiltBuffer == 0) {
        gMsgBuiltBuffer = func_00208B40(0x400);
    }
}
