#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108378[];
extern u8 D_00108388[];

void func_01A40050(s32 a0) {
    s32 v4;
    M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 32);
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 9);
    *(s32 *)(((*(s32 *)a0) * 4) + (*(s32 *)D_00108378)) = 32;
    M(s32, a0, 0x11c) = func_0010F410(8);
    v4 = M(s32, a0, 0x11c);
    if (!ArchiveRead(6, 164, *(s32 *)(*(s32 *)D_00108388))) {
        return;
    }
    M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108388), 0);
}
