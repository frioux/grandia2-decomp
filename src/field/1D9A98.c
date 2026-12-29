#include "common.h"

typedef struct {
    u8 pad0[0x46];
    s8 unk46;
} CmdTask;

s32 ChrTenantOpLoop(s32 arg0, CmdTask *task) {
    task->unk46 = 0;
    return 1;
}
