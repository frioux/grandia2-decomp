#include "common.h"
/* G: 8 */

typedef struct {
    u8 pad0[0x24];
    void *serve; /* set once the server is bound */
} SifRpcClient;

extern SifRpcClient sysIopRpcClient;
extern u8 sysIopRpcSendData[0x20];
extern u8 sysIopRpcRecvBuf[0x20];

extern s32 sceSifBindRpc(SifRpcClient *client, s32 id, s32 mode);
extern s32 sceSifCallRpc(SifRpcClient *client, s32 function, s32 mode, void *send, s32 send_size,
                         void *receive, s32 receive_size, void *end_function, void *end_argument);

/* binds to the sound driver's RPC server and hands it the two buffers */
s32 iopBindDriver(void) {
    s32 i;

    do {
        if (sceSifBindRpc(&sysIopRpcClient, 0x415249, 0) < 0) {
            for (;;) {
            }
        }
        i = 10000;
        do {
        } while (--i != -1);
    } while (sysIopRpcClient.serve == 0);
    i = 10000;
    do {
    } while (--i != -1);
    sceSifCallRpc(&sysIopRpcClient, 0, 3, sysIopRpcSendData, 0x20, sysIopRpcRecvBuf, 0x20, 0, 0);
    return 1;
}
