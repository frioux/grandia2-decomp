/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void func_002A8200(void) {
}

void func_002A8208(void) {
}

s32 _sceFsLock(void) {
    return 0;
}

void _sceFsUnlock(void) {
}

void _sceFsIntr(void) {
}

typedef struct {
    s32 fd;
    s32 flags;
    s32 unk8[2];
} FileSlot;

typedef struct {
    u8 unk0[0x24];
    void *serve;
} ClientData;

extern s32 _sceFsInitDone;
extern s32 _sceFsRecvBuf[];
extern u8 _sceFsReadEdges[];
extern ClientData _sceFsClient;
typedef struct {
    u8 bytes[4];
} Version;
extern Version _sceFsIopVersion;
extern FileSlot _sceFsFdTable[];
extern void sceSifInitRpc(s32);
extern s32 sceSifBindRpc(ClientData *, s32, s32);
extern void sceSifWriteBackDCache(void *, s32);
extern s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 sceFsInit(void) {
    FileSlot *slot;
    s32 i;

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&_sceFsClient, 0x80000001, 0) < 0) {
            return -1;
        }
        if (_sceFsClient.serve != 0) {
            break;
        }
        for (i = 0x100000; --i != -1;) {
        }
    }
    for (slot = _sceFsFdTable; slot < _sceFsFdTable + 16; slot++) {
        slot->flags = 0;
    }
    sceSifWriteBackDCache(_sceFsReadEdges, 0x40);
    if (sceSifCallRpc(&_sceFsClient, 0xFF, 0, 0, 0, _sceFsRecvBuf, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    _sceFsIopVersion = *(Version *) ((u32) _sceFsRecvBuf | 0x20000000);
    _sceFsInitDone = 1;
    return 0;
}
