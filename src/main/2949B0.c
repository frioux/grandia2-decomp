/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_mc.h"

/* volatile in delay slots */
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern volatile s32 _sceCdNCmdBusy;
void _sceCdSemaInit(void);
s32 CreateSema(SemaParam *);

void _sceCdSemaInit(void) {
    SemaParam a;

    if (_sceCdNCmdSema == -1 || _sceCdSCmdSema == -1) {
        a.option = 0;
        a.initCount = 1;
        a.maxCount = 1;
        _sceCdNCmdSema = CreateSema(&a);
        _sceCdSCmdSema = CreateSema(&a);
        a.initCount = 0;
        _sceCdCbSema = CreateSema(&a);
        _sceCdNCmdBusy = 0;
    }
}
