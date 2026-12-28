#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108384[];

void func_01823370(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0xc)) {
    case 1:
        ArchiveReadAsync(5, 0x12e, 0);
        M(s32, v4, 0xc)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 0);
            *(s32 *)v4 = func_0010F748(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 2);
            if (v8 != *(s32 *)(*(s32 *)D_00108384)) {
                M(s32, v4, 0x4) = func_0010F748(((u8 *)&v8));
            } else {
                M(s32, v4, 0x4) = 0;
            }
            M(s32, v4, 0x8) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 1);
            BattleFree(*(s32 *)(*(s32 *)D_00108384));
            M(s32, v4, 0xc) = 0;
        }
        break;
    }
}
