/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"



extern s32 _sceCdDebug;
extern volatile s32 _sceCdNCmdBusy;
extern sceSifClientData _sceCdNCmdClient;
void _sceCdSleep(u16);
s32 sceCdSync(s32);
void printf(s32, ...);
s32 sceSifCheckStatRpc(void *);
extern u8 _sceCdNCmdWaitStr[];
s32 sceCdSync(s32 arg0) {
    if (arg0 == 0) {
        if (_sceCdDebug > 0) {
            printf(_sceCdNCmdWaitStr);
        }
        while (_sceCdNCmdBusy != 0 || sceSifCheckStatRpc(&_sceCdNCmdClient) != 0) {
            _sceCdSleep(0x3C);
        }
        return 0;
    }
    if (_sceCdNCmdBusy != 0 || sceSifCheckStatRpc(&_sceCdNCmdClient) != 0) {
        return 1;
    }
    return 0;
}
