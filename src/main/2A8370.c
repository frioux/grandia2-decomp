/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002AB880(s32 *, s32 *, s32);
extern s32 _sceLibkernelVersionNo;
extern s32 *D_003FA74C;
extern s32 _sceFsIopVersion;
extern void memset(s32 *, s32, s32);
extern s32 _sceFsInitDone;

s32 func_002A8370(void) {
    s32 var_s0;

    var_s0 = 0;
    if (func_002AB880(&_sceFsIopVersion, &_sceLibkernelVersionNo, 4) != 0) {
        var_s0 = func_002AB880(&_sceFsIopVersion, D_003FA74C, 4) != 0;
    }
    return var_s0;
}

s32 sceFsReset(void) {
    _sceFsInitDone = 0;
    memset(&_sceFsIopVersion, 0, 4);
    return 0;
}

typedef char *va_list;

typedef struct {
    s32 flags;      /* the handle, for calls on an open file */
    s32 mode;
    char name[0x400];
} OpenArgs;

typedef struct {
    s32 fd;
    s32 offset;
    s32 whence;
} SeekArgs;

typedef struct {
    s32 fd;
    s32 flags;
    s32 unk8[2];
} FileSlot;

extern s32 D_003FA748;
extern OpenArgs _sceFsSendBuf;
extern s32 _sceFsRecvBuf[];
extern u8 _sceFsClient[];
extern FileSlot _sceFsFdTable[];
extern s32 sceFsInit();
extern s32 func_002A8210(s32, s32);
extern void func_002A8218();
extern void func_002A8220(void);
extern FileSlot *func_002A8168(void);
extern FileSlot *func_002A81D8(u32);
extern s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 func_002A8410(const char *name, s32 flags, ...) {
    OpenArgs *packet = &_sceFsSendBuf;
    FileSlot *slot;
    s32 mode;
    s32 i;
    s32 result;
    if (_sceFsInitDone == 0) {
        sceFsInit();
    }
    if (func_002A8370() != 0) {
        return 0xFFFEFFFC;
    }
    if (func_002A8210(0, 0) != 0) {
        return -0x10;
    }
    slot = func_002A8168();
    if (slot == 0) {
        func_002A8218();
        return -0x13;
    }
    mode = *(s32 *) ((va_list) __builtin_next_arg(flags) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8));
    for (i = 0; i < 0x400; i++) {
        if ((packet->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        packet->name[0x3FF] = 0;
        i = 0x3FF;
    }
    packet->mode = mode;
    packet->flags = flags & 0x0FFFFFFF;
    if (sceSifCallRpc(_sceFsClient, 0, 0, &_sceFsSendBuf, i + 9, _sceFsRecvBuf, 4, 0, 0) < 0) {
        func_002A8218();
        return -1;
    }
    result = *((s32 *) (((u32) _sceFsRecvBuf) | 0x20000000));
    func_002A8218();
    if (result < 0) {
        slot->flags = 0;
        return result;
    }
    slot->fd = result;
    slot->flags |= flags;
    return slot - _sceFsFdTable;
}

s32 func_002A85D0(s32 handle) {
    s32 *args = (s32 *) &_sceFsSendBuf;
    FileSlot *slot = func_002A81D8(handle);
    s32 result;

    if (_sceFsInitDone == 0) {
        return -1;
    }
    if (func_002A8210(1, 0) != 0) {
        return -0x10;
    }
    if (slot == 0 || slot->flags == 0) {
        func_002A8218();
        return -9;
    }
    args[0] = slot->fd;
    if (sceSifCallRpc(_sceFsClient, 1, 0, &_sceFsSendBuf, 4, _sceFsRecvBuf, 4, 0, 0) < 0) {
        func_002A8218();
        return -1;
    }
    slot->flags = 0;
    result = *(s32 *) ((u32) _sceFsRecvBuf | 0x20000000);
    func_002A8218();
    return result;
}

s32 func_002A86C8(s32 handle, s32 offset, s32 whence) {
    SeekArgs *args = (SeekArgs *) &_sceFsSendBuf;
    s32 nowait = 0;
    s32 sema = -1;
    FileSlot *slot = func_002A81D8(handle);
    s32 result;

    if (_sceFsInitDone == 0) {
        return -1;
    }
    if (func_002A8210(4, slot->flags) != 0) {
        return -0x10;
    }
    if (slot == 0 || slot->flags == 0) {
        func_002A8218();
        return -9;
    }
    _sceFsSendBuf.flags = slot->fd;
    args->offset = offset;
    args->whence = whence;
    if (slot->flags & 0x8000) {
        nowait = 1;
        sema = D_003FA748;
    }
    if (sceSifCallRpc(_sceFsClient, 4, nowait, args, 0xC, _sceFsRecvBuf, 4, func_002A8220, (void *) sema) < 0) {
        func_002A8218();
        return -1;
    }
    if (slot->flags & 0x8000) {
        return 0;
    }
    result = *(s32 *) ((u32) _sceFsRecvBuf | 0x20000000);
    func_002A8218();
    return result;
}
