/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#pragma nosched

typedef struct {
    u8 unk0[0x24];
    s32 server;
} RpcClient;

extern RpcClient _sceSifIopHeapClient;
extern s32 _sceSifIopHeapBindState;
s32 sceSifBindRpc(RpcClient *, u32, s32);

s32 sceSifInitIopHeap(void) {
    s32 i;

    while (1) {
        if (sceSifBindRpc(&_sceSifIopHeapClient, 0x80000003, 0) < 0) {
            return -1;
        }
        if (_sceSifIopHeapClient.server != 0) {
            break;
        }
        i = 0x100000;
        while (--i != -1) {
        }
    }
    _sceSifIopHeapBindState = 0;
    return 0;
}
