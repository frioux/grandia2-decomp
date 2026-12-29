/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

s32 sceCdPosToInt(void *arg0) {
    u8 temp_a1;
    u8 temp_a3;
    u8 temp_t0;

    temp_a3 = *(u8 *)((u8 *)(arg0) + 0);
    temp_t0 = *(u8 *)((u8 *)(arg0) + 1);
    temp_a1 = *(u8 *)((u8 *)(arg0) + 2);
    return (((((((temp_a3 >> 4) * 0xA) + (temp_a3 & 0xF)) * 0x3C) + (((temp_t0 >> 4) * 0xA) + (temp_t0 & 0xF))) * 0x4B) + (((temp_a1 >> 4) * 0xA) + (temp_a1 & 0xF))) - 0x96;
}

typedef struct  {
    u32 header[9];
    void *serve;
} sceSifClientData;
extern s32 _sceCdDebug;
extern s32 _sceCdInitBusy;
extern sceSifClientData _sceCdPOffClient;
extern s32 _sceCdPOffCbArg;

s32 _sceCdPOffInit(void);
void _sceCdGenericCallback(s32 *);
void printf(const char *, ...);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
extern char D_00400238[];

s32 _sceCdPOffInit(void) {
    s32 n;
    s32 i;
    sceSifInitRpc(0);
    if (_sceCdInitBusy < 0) {
        n = 0;
        while (1) {
            if (sceSifBindRpc(&_sceCdPOffClient, 0x80000596, 0) < 0) {
                if (_sceCdDebug > 0) {
                    printf(D_00400238);
                }
                for (i = 0x100000; i != (-1); i--) {
                }
                continue;
            }
            if (_sceCdPOffClient.serve != 0) {
                break;
            }
            for (i = 0x100000; i != (-1); i--) {
            }
            if ((n++) > 0x10) {
                return 0;
            }
        }
        do {
            _sceCdInitBusy = 0;
        } while (0);
    }
    _sceCdPOffCbArg = 0xB;
    if (sceSifCallRpc(&_sceCdPOffClient, 1, 1, NULL, 0, NULL, 0, _sceCdGenericCallback, &_sceCdPOffCbArg) < 0) {
        return 0;
    }
    return 1;
}
