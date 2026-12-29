/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceSifIopHeapBindState;

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern u8 _sceSifIopHeapClient[];
extern s32 _sceSifIopHeapRecvBuf[];
extern s32 D_114C7C0;

s32 sceSifFreeIopHeap(s32 value) {
    if (_sceSifIopHeapBindState < 0) {
        return 0;
    }
    D_114C7C0 = value;
    if (sceSifCallRpc(_sceSifIopHeapClient, 2, 0, &D_114C7C0, 4, _sceSifIopHeapRecvBuf, 4, NULL, NULL) < 0) {
        return -1;
    }
    return _sceSifIopHeapRecvBuf[0];
}

typedef struct {
    s32 mode;
    char name[0xFC];
} PathArgs;

extern s32 _sceSifIopHeapBindState;
extern PathArgs _sceSifIopHeapLoadArgs;
extern u8 _sceSifIopHeapClient[];
extern s32 _sceSifIopHeapRecvBuf[];
extern s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 sceSifLoadIopHeap(const char *name, s32 mode) {
    s32 i;

    if (_sceSifIopHeapBindState < 0) {
        return 0;
    }
    for (i = 0; i < 0xFC; i++) {
        if ((_sceSifIopHeapLoadArgs.name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 0xFC) {
        _sceSifIopHeapLoadArgs.name[0xFB] = 0;
        i = 0xFB;
    }
    _sceSifIopHeapLoadArgs.mode = mode;
    _sceSifIopHeapLoadArgs.name[0xFB] = 0;
    if (sceSifCallRpc(_sceSifIopHeapClient, 3, 0, &_sceSifIopHeapLoadArgs, i + 5, _sceSifIopHeapRecvBuf, 4, 0, 0) < 0) {
        return -1;
    }
    return _sceSifIopHeapRecvBuf[0];
}
