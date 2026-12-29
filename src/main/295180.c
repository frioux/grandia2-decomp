/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern s32 _sceCdNCmdRecvBuf[];
extern sceSifClientData _sceCdNCmdClient;
s32 _sceCdCheckNCmd(s32);
s32 sceCdNCmdDiskReady(void);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);

s32 sceCdNCmdDiskReady(void) {
    if (_sceCdCheckNCmd(2) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&_sceCdNCmdClient, 0xE, 0, NULL, 0, _sceCdNCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    SignalSema(_sceCdNCmdSema);
    return *(s32 *)UNCACHED(_sceCdNCmdRecvBuf);
}
