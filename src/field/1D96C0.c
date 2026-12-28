#include "common.h"

extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);
extern void func_00192308(s32, s32);

typedef struct {
    u8 pad0[8];
    s16 id;
} CmdData;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x42];
    CmdData *data;
} CmdTask;

/* A command handler; the last two arguments are the command's. */
s32 func_001D96C0(s32 arg0, s32 arg1, s32 arg2, s32 sound) {
    SndPlay(SndAlloc(sound), sound);
    return 0;
}

s16 func_001D96F8(s32 arg0, CmdTask *task) {
    CmdData *data = task->data;
    s16 id;
    u16 flag;

    task->flags &= ~3;
    id = data->id;
    flag = data->id;
    if (id != 0) {
        if (id <= 1000) {
            func_00192308((u16)(flag + 0xF80), 1);
        } else {
            func_00192308((u16)(flag + 0x618), 1);
        }
        id = 0;
    }
    return id;
}

s32 func_001D9758(s32 arg0, s32 arg1, s32 first, s32 second) {
    if (first != 0) {
        func_00192308(first & 0xFFFF, 1);
    }
    if (second != 0) {
        func_00192308(second & 0xFFFF, 1);
    }
    return 0;
}

s32 func_001D97A0(s32 arg0, CmdTask *task) {
    task->flags &= ~4;
    return 0;
}

s32 func_001D97B8(s32 arg0, CmdTask *task) {
    task->flags |= 4;
    return 0;
}
