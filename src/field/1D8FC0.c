#include "common.h"

typedef struct {
    u8 pad0[7];
    u8 flags;
} CmdData;

typedef struct {
    u8 pad0[0x4C];
    CmdData *data;
} CmdTask;

s32 ChrTenantOpSightOn(s32 arg0, CmdTask *task) {
    task->data->flags |= 4;
    return 0;
}
