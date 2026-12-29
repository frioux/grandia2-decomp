#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108388[];

void func_01200058(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x24) = func_0010F410(4);
    if (!(ArchiveRead(5, ((((*(s32 *)a0) - (*(s32 *)a0 < 51 ? 1 : 21)) * 5) - 1), *(s32 *)(*(s32 *)D_00108388)))) return;
    v8 = PackEntry(*(s32 *)(*(s32 *)D_00108388), 0);
    *(s32 *)v4 = func_0010F748(((u8 *)&v8));
    *(s32 *)(*(s32 *)v4) = ((*(s32 *)(*(s32 *)v4)) & 0xfffffff8);
}
