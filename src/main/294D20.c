/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
} sceCdlFILE;
typedef struct {
    sceCdlFILE file;
    char name[256];
    void *addr;
} SearchFileBuf;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 _sceCdDebug;
extern s32 _sceCdNCmdNum;
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern s32 _sceCdSearchFileBind;
extern s32 _sceCdThreadId;
extern u8 _sceCdThreadStatus[];
extern SearchFileBuf _sceCdSearchFileBuf;
extern s32 _sceCdSearchFileRecvBuf[];
extern sceSifClientData _sceCdSearchFileClient;
s32 _sceCdSemaInit(void);
s32 sceCdSync(s32);
s32 printf(const char *, ...);
void *memcpy(void *, const void *, u32);
s32 sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 sceSifWriteBackDCache(void *, s32);
s32 ReferThreadStatus(s32, void *);
s32 SignalSema(s32);
s32 PollSema(s32);
extern char _sceCdSearchFileBindErrStr[];
extern char _sceCdSearchCallFmt[];
extern char _sceCdSearchNameFmt[];
extern char _sceCdSearchSizeFmt[];
extern char _sceCdSearchLbnFmt[];

s32 sceCdSearchFile(sceCdlFILE *fp, const char *name) {
    s32 i;
    s32 ret;
    s32 j;

    _sceCdSemaInit();
    if (_sceCdNCmdSema != PollSema(_sceCdNCmdSema)) {
        return 0;
    }
    _sceCdNCmdNum = 1;
    ReferThreadStatus(_sceCdThreadId, _sceCdThreadStatus);
    if (sceCdSync(1) != 0) {
        goto fail;
    }
    do {
        sceSifInitRpc(0);
        j = _sceCdSearchFileBind;
    } while (0);
    if (j < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCdSearchFileClient, 0x80000597, 0) < 0) {
                if (_sceCdDebug > 0) {
                    printf(_sceCdSearchFileBindErrStr);
                }
                for (j = 0x100000; j != -1; j--) {
                }
                continue;
            }
            if (_sceCdSearchFileClient.serve != 0) {
                break;
            }
            for (j = 0x100000; j != -1; j--) {
            }
        }
        _sceCdSearchFileBind = 0;
    }
    for (i = 0; i < 256; i++) {
        if ((_sceCdSearchFileBuf.name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 256) {
        _sceCdSearchFileBuf.name[255] = 0;
    }
    _sceCdSearchFileBuf.addr = &_sceCdSearchFileBuf;
    if (_sceCdDebug > 0) {
        printf(_sceCdSearchCallFmt, _sceCdSearchFileBuf.name);
    }
    sceSifWriteBackDCache(&_sceCdSearchFileBuf, sizeof(SearchFileBuf));
    if (sceSifCallRpc(&_sceCdSearchFileClient, 0, 0, &_sceCdSearchFileBuf, sizeof(SearchFileBuf), _sceCdSearchFileRecvBuf, 4, NULL, NULL) < 0) {
    fail:
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    memcpy(fp, (void *)UNCACHED(&_sceCdSearchFileBuf), sizeof(sceCdlFILE));
    if (_sceCdDebug > 0) {
        printf(_sceCdSearchNameFmt, fp->name);
    }
    if (_sceCdDebug > 0) {
        printf(_sceCdSearchSizeFmt, fp->size);
    }
    do {
        if (_sceCdDebug > 0) {
            printf(_sceCdSearchLbnFmt, fp->lsn);
        }
        ret = *(s32 *)UNCACHED(_sceCdSearchFileRecvBuf);
        SignalSema(_sceCdNCmdSema);
    } while (0);
    return ret;
}
