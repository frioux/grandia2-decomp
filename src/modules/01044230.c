#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01044230(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (*(s32 *)v4) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 7), 0);
        (*(s32 *)v4)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            *(s32 *)v4 = 0;
        }
        break;
    }
}
