/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 757 */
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
typedef union sceSifLoadBuf {
    struct {
          s32 result;
          s32 argLen;
          char path[0xFC];
          char args[0xFC];
    } module;
    struct {
          s32 addr;
          s32 type;
          union {
            u8 b;
            u16 h;
            u32 w;
        } value;
    } val;
      u8 raw[0x200];
} sceSifLoadBuf;
extern sceSifLoadBuf _sceSifLoadBuf;
extern sceSifClientData _sceSifLoadClient;
struct _sif_queue_data;
struct _sif_serve_data;
s32 _sceSifLoadFileInit(void);
s32 _sceSifLoadFileVersionMismatch(void);
s32 func_002A9280(s32, s32, void *, s32 *);
typedef struct {
    u8 b[0xFC];
} Blk;
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, s32, s32);
void *memcpy(void *, void *, s32);
s32 func_002A9280(s32 arg0, s32 len, void *src, s32 *out) {
    s32 r;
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
    if (sceSifCallRpc(&_sceSifLoadClient, 7, 0, &_sceSifLoadBuf, 0x200, &_sceSifLoadBuf, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    *out = _sceSifLoadBuf.module.argLen;
    r = _sceSifLoadBuf.module.result;
    return r;
}
