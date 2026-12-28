/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct _sif_rpc_data {
    void *paddr;
    u32 pid;
    s32 tid;
    u32 mode;
} sceSifRpcData;
typedef void (*sceSifEndFunc)(void *);
typedef void *(*sceSifRpcFunc)(u32 fno, void *data, s32 size);
struct _sif_serve_data;

typedef struct _sif_client_data {
    sceSifRpcData rpcd;
    u32 command;
    void *buff;
    void *cbuff;
    sceSifEndFunc func;
    void *para;
    struct _sif_serve_data *serve;
} sceSifClientData;
struct _sif_queue_data;

typedef struct _sif_serve_data {
    u32 command;
    sceSifRpcFunc func;
    void *buff;
    s32 size;
    sceSifRpcFunc cfunc;
    void *cbuff;
    s32 csize;
    sceSifClientData *client;
    void *paddr;
    u32 fno;
    void *receive;
    s32 rsize;
    s32 rmode;
    u32 rid;
    struct _sif_serve_data *link;
    struct _sif_serve_data *next;
    struct _sif_queue_data *base;
} sceSifServeData;

typedef struct _sif_queue_data {
    s32 key;
    s32 active;
    struct _sif_serve_data *link;
    struct _sif_serve_data *start;
    struct _sif_serve_data *end;
    struct _sif_queue_data *next;
} sceSifQueueData;

typedef struct ThreadParam {
    s32 status;
    void *entry;
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
    s32 waitType;
    s32 waitId;
    s32 wakeupCount;
} ThreadParam;
extern s32 D_003F9F40;
extern s32 D_003F9F44;
extern volatile s32 D_003F9F54;
extern s32 D_003F9F74;
extern sceSifClientData D_01147920;
extern s32 D_011464C0;
extern struct ThreadParam D_011464C8;
struct _sif_queue_data;
struct _sif_serve_data;
s32 func_00295EB8(s32);
void _sceCdSemaInit(void);
s32 func_00295E48(s32);
void printf(s32, ...);
void sceSifInitRpc(s32);
s32 ReferThreadStatus(s32, void *);
s32 SignalSema(s32);
s32 PollSema(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
extern char D_004003C8[];
extern char D_004003F0[];
s32 func_00295EB8(s32 arg0) {
    s32 i;

    _sceCdSemaInit();
    if (D_003F9F54 != PollSema(D_003F9F54)) {
        if (D_003F9F40 > 0) {
            printf(D_004003C8, arg0, D_003F9F44);
        }
        return 0;
    }
    D_003F9F44 = arg0;
    ReferThreadStatus(D_011464C0, &D_011464C8);
    if (func_00295E48(1) != 0) {
        SignalSema(D_003F9F54);
        return 0;
    }
    sceSifInitRpc(0);
    i = D_003F9F74;
    if (i < 0) {
        while (1) {
            if (sceSifBindRpc(&D_01147920, 0x80000593, 0) < 0) {
                if (D_003F9F40 > 0) {
                    printf(D_004003F0);
                }
                for (i = 0x100000; i != -1; i--) {
                }
                continue;
            }
            if (D_01147920.serve != 0) {
                break;
            }
            for (i = 0x100000; i != -1; i--) {
            }
        }
        D_003F9F74 = 0;
    }
    return 1;
}
