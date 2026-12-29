/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceCdCbThreadId;
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern volatile s32 _sceCdNCmdBusy;
extern volatile s32 _sceCdInitRunning;
extern void (*sceCdCbfunc)(s32);
extern volatile s32 sceCdCbfunc_num;
extern s32 _sceCdCbCmd;
void _sceCdGenericCallback(s32 *);
s32 iSignalSema(s32);

void _sceCdGenericCallback(s32 *arg0) {
    (*(volatile s32 *)&_sceCdCbCmd) = *arg0;
    sceCdCbfunc_num = (*(volatile s32 *)&_sceCdCbCmd);
    if (_sceCdInitRunning != 0 && (*(volatile s32 *)&_sceCdCbCmd) == 0xB) {
        (*(volatile s32 *)&_sceCdCbCmd) = 0;
        _sceCdNCmdBusy = 0;
        return;
    }
    iSignalSema(_sceCdNCmdSema);
    if (_sceCdCbThreadId != 0 && sceCdCbfunc != 0) {
        iSignalSema(_sceCdCbSema);
    } else {
        _sceCdNCmdBusy = 0;
    }
    (*(volatile s32 *)&_sceCdCbCmd) = 0;
}
