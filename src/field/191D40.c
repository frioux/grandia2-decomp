#include "common.h"

extern void MsgPageDismiss();
extern void MsgSoundState();
extern void MsgUpdate();
extern void MsgScriptTick();
extern void func_00191CC8();
extern void func_00194118();
extern s32 func_00208B40(s32);
extern s32 gMsgBuiltBuffer;

void func_00191D40(void) {
    MsgScriptTick();
    MsgUpdate();
    MsgPageDismiss();
    MsgSoundState();
}

void func_00191D70(void) {
    func_00194118();
    func_00191CC8();
}

void func_00191D90(void) {
    if (gMsgBuiltBuffer == 0) {
        gMsgBuiltBuffer = func_00208B40(0x400);
    }
}
