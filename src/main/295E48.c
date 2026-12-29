/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"



extern s32 _sceCdDebug;
extern sceSifClientData _sceCdSCmdClient;
void _sceCdSleep(u16);
s32 sceCdSyncS(s32);
void printf(s32, ...);
s32 sceSifCheckStatRpc(void *);
extern u8 _sceCdSCmdWaitStr[];
s32 sceCdSyncS(s32 arg0) {
    if (arg0 == 0) {
        if (_sceCdDebug > 0) {
            printf(_sceCdSCmdWaitStr);
        }
        while (sceSifCheckStatRpc(&_sceCdSCmdClient) != 0) {
            _sceCdSleep(0x78);
        }
        return 0;
    }
    return sceSifCheckStatRpc(&_sceCdSCmdClient);
}
