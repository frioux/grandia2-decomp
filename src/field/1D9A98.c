#include "common.h"

typedef struct {
    u8 pad0[0x46];
    s8 unk46;
} CmdTask;

s32 func_001D9A98(s32 arg0, CmdTask *task) {
    task->unk46 = 0;
    return 1;
}
