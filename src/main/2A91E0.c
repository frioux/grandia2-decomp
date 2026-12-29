/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"

extern s32 memcmp(s32 *, s32 *, s32);
extern s32 _sceLibkernelVersionNo;
extern s32 *_sceSifLoadWildVersion;
extern s32 _sceSifLoadIopVersion;
extern void memset(s32 *, s32, s32);
extern s32 _sceSifLoadBindState;

s32 _sceSifLoadFileVersionMismatch(void) {
    s32 var_s0;

    var_s0 = 0;
    if (memcmp(&_sceSifLoadIopVersion, &_sceLibkernelVersionNo, 4) != 0) {
        var_s0 = memcmp(&_sceSifLoadIopVersion, _sceSifLoadWildVersion, 4) != 0;
    }
    return var_s0;
}

s32 sceSifLoadFileReset(void) {
    _sceSifLoadBindState = -1;
    memset(&_sceSifLoadIopVersion, 0, 4);
    return 0;
}

extern sceSifLoadBuf _sceSifLoadBuf;
extern sceSifClientData _sceSifLoadClient;
s32 _sceSifLoadFileInit(void);
s32 _sceSifLoadFileVersionMismatch(void);
s32 _sceSifLoadModuleBuffer(s32, s32, void *);
typedef struct {
    u8 b[0xFC];
} Blk;
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, s32, s32);
void *memcpy(void *, void *, s32);
s32 _sceSifLoadModuleBuffer(s32 arg0, s32 len, void *src) {
    if (_sceSifLoadFileInit() < 0) {
        return 0xFFFF0000;
    }
    if (_sceSifLoadFileVersionMismatch() != 0) {
        return 0xFFFEFFFC;
    }
    _sceSifLoadBuf.module.result = arg0;
    if (src != ((void *)0)) {
        if (len >= 0xFD) {
            *(Blk *)_sceSifLoadBuf.module.args = *(Blk *)src;
            _sceSifLoadBuf.module.argLen = 0xFC;
        } else {
            memcpy(_sceSifLoadBuf.module.args, src, len);
            _sceSifLoadBuf.module.argLen = len;
        }
    } else {
        _sceSifLoadBuf.module.argLen = 0;
    }
    if (sceSifCallRpc(&_sceSifLoadClient, 6, 0, &_sceSifLoadBuf, 0x200, &_sceSifLoadBuf, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return _sceSifLoadBuf.module.result;
}
