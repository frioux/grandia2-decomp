/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u8 type;
    u8 id;
} Command;

typedef struct {
    s32 next;
    s32 count;
    Command commands[0x200];
} CommandQueue;

s32 iSignalSema(s32);
s32 _iSuspendThread(s32);
extern s32 _sceKernelHelperThreadId;
extern s32 _sceKernelHelperSema;
extern CommandQueue _sceKernelHelperQueue;

s32 iSuspendThread(s32 id) {
    register s32 result __asm__("$2");
    s32 current, i;

    __asm__ volatile("addiu $3,$0,-47\n\tsyscall" : "=r"(result) : : "$3");
    current = result;
    if (current != id) {
        return _iSuspendThread(id);
    }
    if ((u32)current >= 0x100 || _sceKernelHelperThreadId == 0) {
        return -1;
    }
    i = _sceKernelHelperQueue.count & 0x1FF;
    _sceKernelHelperQueue.count = i + 1;
    _sceKernelHelperQueue.commands[i].type = 2;
    _sceKernelHelperQueue.commands[i].id = current;
    iSignalSema(_sceKernelHelperSema);
    return current;
}
