/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u8 c[8];
} Str8;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 _sceCdSCmdSema;
extern s32 D_01147500[];
extern sceSifClientData _sceCdSCmdClient;
s32 _sceCdCheckSCmd(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);

s32 func_002967A8(Str8 *out, s32 *status) {
    s32 r;

    if (_sceCdCheckSCmd(4) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 6, 0, NULL, 0, D_01147500, 0x10, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return 0;
    }
    *out = *(Str8 *)UNCACHED(&D_01147500[2]);
    *status = *(s32 *)UNCACHED(&D_01147500[1]);
    r = *(s32 *)UNCACHED(D_01147500);
    SignalSema(_sceCdSCmdSema);
    return r;
}
