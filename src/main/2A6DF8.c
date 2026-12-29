/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 RemoveDmacHandler(s32, s32);
extern s32 DisableDmac(s32);
extern s32 _sceSifCmdInitDone;
extern s32 _sceSifCmdDmacHandlerId;

void sceSifExitCmd(void) {
    DisableDmac(5);
    RemoveDmacHandler(5, _sceSifCmdDmacHandlerId);
    _sceSifCmdInitDone = 0;
}

typedef struct {
    s32 pad[5];
    s32 unk14;
    s32 unk18;
} S;
extern S _sceSifCmdData;

s32 sceSifSetCmdBuffer(s32 a, s32 b) {
    s32 old = _sceSifCmdData.unk14;

    _sceSifCmdData.unk14 = a;
    _sceSifCmdData.unk18 = b;
    return old;
}
