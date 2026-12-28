/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    s32 result;
    s32 mcservVersion;
    s32 mcmanVersion;
} McRecv;

extern s32 _sceMcCmdNo;
extern sceSifClientData _sceMcClient;
extern McRecv _sceMcRecvBuf;
s32 sceSifCheckStatRpc(sceSifClientData *);

s32 sceMcSync(s32 mode, s32 *cmd, s32 *result) {
    s32 r;
    s32 i;

    if (_sceMcCmdNo == 0) {
        return -1;
    }
    r = sceSifCheckStatRpc(&_sceMcClient);
    if (mode == 0 && r != 0) {
        while (sceSifCheckStatRpc(&_sceMcClient) != 0) {
            for (i = 100000; i != 0; i--) {
            }
        }
        r = 0;
    }
    r = (r == 0);
    if (cmd != NULL) {
        *cmd = _sceMcCmdNo;
    }
    if (r) {
        _sceMcCmdNo = 0;
        if (result != NULL) {
            *result = _sceMcRecvBuf.result;
        }
    }
    return r;
}
