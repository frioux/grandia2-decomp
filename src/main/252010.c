#include "common.h"

extern s32 func_00254F88(s32);


typedef struct {
    u8 pad;
    u8 result;
    u8 pad2[10];
    s32 index;
} Task;

typedef struct {
    u8 pad[0x38];
    s32 handle;
    u8 pad2[0x40];
} Entry;

extern Entry sndBgmChannels[];

s32 func_00252010(Task *task) {
    switch (func_00254F88(sndBgmChannels[task->index].handle)) {
    case 1:
        task->result = 0;
        return 3;
    case 0:
        task->result = 0;
        return 1;
    case 2:
        task->result = 2;
        return 2;
    case -25:
    case 5:
    default:
        task->result = 4;
        return 4;
    }
}
