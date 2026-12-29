/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceSifIopHeapBindState;

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern u8 _sceSifIopHeapClient[];
extern s32 _sceSifIopHeapRecvBuf;
extern s32 D_114C780;

s32 sceSifAllocIopHeap(s32 value) {
    if (_sceSifIopHeapBindState >= 0) {
        D_114C780 = value;
        if (sceSifCallRpc(_sceSifIopHeapClient, 1, 0, &D_114C780, 4, &_sceSifIopHeapRecvBuf, 4, NULL, NULL) >= 0) {
            return _sceSifIopHeapRecvBuf;
        }
    }
    return 0;
}
