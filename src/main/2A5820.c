#include "common.h"

void func_002A6A48(s32, ...);
typedef struct { u8 type; u8 val; } Cmd;
typedef struct { s32 idx; s32 pad; Cmd cmds[512]; } CmdQueue;
extern s32 D_01149570;
extern char D_004010C8[];
s32 WaitSema(s32);
void RotateThreadReadyQueue(u8);
void WakeupThread(u8);
void SuspendThread(u8);
void func_002A5820(CmdQueue *q) {
    s32 i;
    for (;;) {
        WaitSema(D_01149570);
        i = q->idx & 0x1FF;
        q->idx = i + 1;
        switch (q->cmds[i].type) {
        case 0:
            WakeupThread(q->cmds[i].val);
            break;
        case 1:
            RotateThreadReadyQueue(q->cmds[i].val);
            break;
        case 2:
            SuspendThread(q->cmds[i].val);
            break;
        default:
            func_002A6A48(D_004010C8);
            break;
        }
    }
}
