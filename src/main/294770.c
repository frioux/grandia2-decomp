/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */
extern void _sceCdCallbackThread(void);
extern s32 _sceCdDebug;
extern s32 _sceCdCbThreadId;
extern s32 _sceCdCbSema;
extern volatile s32 _sceCdNCmdBusy;
extern void (*sceCdCbfunc)(s32);
extern volatile s32 sceCdCbfunc_num;
extern s32 _sceCdCbCmd;
s32 _sceCdPOffInit(void);
void printf(const char *, ...);
void ExitDeleteThread(void);
void WaitSema(s32);
extern char D_00400210[];

void _sceCdCallbackThread(void) {
    while (1) {
        WaitSema(_sceCdCbSema);
        if (_sceCdCbCmd == -1) {
            _sceCdNCmdBusy = 0;
            _sceCdCbThreadId = 0;
            _sceCdCbCmd = 0;
            ExitDeleteThread();
        }
        if (_sceCdDebug > 0) {
            printf(D_00400210, sceCdCbfunc, sceCdCbfunc_num);
        }
        if (sceCdCbfunc != NULL && sceCdCbfunc_num != 0) {
            sceCdCbfunc(sceCdCbfunc_num);
        }
        if (sceCdCbfunc_num == 0xB) {
            _sceCdPOffInit();
        }
        _sceCdNCmdBusy = 0;
    }
}
